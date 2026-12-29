//! Optional changes to the planned lyric. No gain measurement or automatic
//! compressor on the audio path. A singer can still shape each note with EFFORT.
use super::*;

#[derive(Default, Clone, Copy)]
pub(super) struct Singing {
    pub balance: bool,
    pub diction: bool,
}

// Corrections in dB for two pitches of each body. Measured on held vowels in
// Rack (Eco), leaving about 3 dB of contrast with [ɑ]. Limit the boost even
// when a different pitch or body makes a vowel unusually quiet.
#[derive(Default, Clone, Copy)]
pub(super) struct Nucleus {
    pub balance: bool,
    pub weak: bool,
    pub voiced_stop: bool,
    gain_db: [f64; 2],
}

impl Nucleus {
    pub fn new(s: &Sung, options: Singing, female: f64) -> Self {
        let single_stop = s.syl.coda.len() == 1
            && matches!(s.syl.coda[0].ipa.as_str(), "b" | "d")
            && s.vowels().1.is_none();
        let gain_db = match s.vowels().0.as_str() {
            "i" => [[2.5, 4.0], [0.0, 4.0]],
            "u" => [[3.5, 4.0], [2.3, 4.0]],
            "ɪ" => [[0.5, 1.8], [0.6, 3.5]],
            "ɝ" | "ɚ" => [[0.0, 0.0], [1.0, 2.5]],
            _ => [[0.0; 2]; 2],
        };
        Self {
            balance: options.balance,
            weak: options.diction && s.syl.nucleus.stress == Some(0),
            voiced_stop: options.diction && single_stop,
            gain_db: std::array::from_fn(|i| gain_db[0][i] + female * (gain_db[1][i] - gain_db[0][i])),
        }
    }

    fn gain(self, hz: f64, female: f64) -> f32 {
        if !self.balance || self.gain_db == [0.0; 2] { return 1.0; }
        // E3..C4 and A3..E4. Interpolate in semitones, clamp outside the measured range.
        let semis = 12.0 * (hz / 164.81378).log2() - female * 5.0;
        let t = (semis / (8.0 - female)).clamp(0.0, 1.0);
        let db = self.gain_db[0] + t * (self.gain_db[1] - self.gain_db[0]);
        10f64.powf(db.clamp(0.0, 4.0) / 20.0) as f32
    }
}

pub(super) struct VowelEnvelope {
    pub nucleus: Nucleus,
    pub start: f64,
    pub gain: f32,
    target: f32,
    attack: f32,
    release: f32,
}

impl VowelEnvelope {
    pub fn new(fs: f64) -> Self {
        let coef = |seconds: f64| (1.0 - (-1.0 / (fs * seconds)).exp()) as f32;
        Self { nucleus: Nucleus::default(), start: 0.0, gain: 1.0, target: 1.0,
               attack: coef(0.016), release: coef(0.005) }
    }

    // Start after the onset, ramp back to unity as the mouth closes. Never
    // depend on a lyric pointer once the gate closes.
    pub fn set(&mut self, now: f64, hz: f64, female: f64, held: bool) -> f64 {
        let age = now - self.start;
        self.target = if held && age >= 0.010 { self.nucleus.gain(hz, female) } else { 1.0 };
        if held && self.nucleus.weak {
            1.0 - 0.07 * (age / 0.035).clamp(0.0, 1.0)
        } else {
            1.0
        }
    }

    pub fn close(&mut self) {
        self.target = 1.0;
    }

    #[inline]
    pub fn tick(&mut self) -> f32 {
        let delta = self.target - self.gain;
        self.gain += if delta > 0.0 { self.attack } else { self.release } * delta;
        if delta.abs() < 0.00005 { self.gain = self.target; }
        self.gain
    }
}

/// Use the steady vowel of [gold] and [glo] for these two sound patterns.
/// The glide can obscure the final LD or add noise after a sustained GL + O.
/// Match sounds so that capitalization does not matter. Literal IPA wins.
pub(super) fn steady_o(s: &Sung) -> bool {
    let syl = &s.syl;
    if syl.text.starts_with('[') || syl.nucleus.ipa != "oʊ" {
        return false;
    }
    match (syl.onset.as_slice(), syl.coda.as_slice()) {
        ([g], [l, d]) => g.ipa == "g" && l.ipa == "l" && d.ipa == "d",
        ([g, l], []) => g.ipa == "g" && l.ipa == "l",
        _ => false,
    }
}

/// Shape a single initial stop after the score has been scaled. The narrow
/// opening late in a G lets voicing start before the release. Leaving the
/// port open for the full closure can turn "goat" into "moat".
pub(super) fn velar_stop(on: &mut Vec<Gesture>) {
    let mut lead = None;
    for g in on.iter_mut() {
        // Only the tongue closure has a TbY target. The planner also gives
        // the jaw and tongue approach the same consonant label.
        if matches!(g.label_str(), "g" | "k") && g.targets.has(ArticKey::TbY) {
            g.targets.set(ArticKey::TbX, 1.85);
            if g.label_str() == "g" {
                let span = g.t1 - g.t0;
                g.t1 -= 0.04 * span;
                // Keep the original velum closure against the NASAL knob.
                // Equal weights at the peak give a 0.13 opening, then close
                // again before the tongue releases. Scale with the Lab timing.
                let port = 2.0 * 0.13 - NEUTRAL.velum;
                lead = Some(Gesture::new(
                    g.t0 + 0.38 * span, g.t1 - 0.14 * span,
                    0.17 * span, 0.14 * span, g.strength,
                    Targets::default().with(ArticKey::Velum, port),
                ).label("prevoice").tag(LYR_TAG));
            }
        } else if g.label_str() == "aspiration" {
            // K only. Start the air 14 ms earlier and end it 8 ms later
            // for the standard 80 ms aspiration. Leave the vowel on its cue.
            let span = g.t1 - g.t0;
            g.t0 -= 0.175 * span;
            g.t1 += 0.10 * span;
        }
    }
    if let Some(g) = lead { on.push(g); }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn balance_is_bounded_and_leaves_the_burst_alone() {
        for fs in [44100., 48000., 96000.] {
            for female in [0.0, 0.5, 1.0] {
                let options = Singing { balance: true, diction: false };
                let mut e = VowelEnvelope::new(fs);
                for syl in read_lyrics("see two ship bed ah") {
                    e.nucleus = Nucleus::new(&syl, options, female);
                    for hz in [65., 165., 261., 330., 880.] {
                        let factor = e.nucleus.gain(hz, female);
                        assert!((1.0..=1.585).contains(&factor));
                        if syl.syl.text == "ah" { assert_eq!(factor, 1.0); }
                    }
                }
                e.nucleus = Nucleus::new(&read_lyrics("see")[0], options, female);
                e.start = 0.15;
                assert_eq!(e.set(0.13, 330., female, true), 1.);
                for _ in 0..100 { assert_eq!(e.tick(), 1.0); }
                e.set(0.17, 330., female, true);
                for _ in 0..(0.14 * fs) as usize { e.tick(); }
                assert!(e.gain > 1.55);
                e.close();
                for _ in 0..(0.06 * fs) as usize { e.tick(); }
                assert_eq!(e.gain, 1.0);
            }
        }
    }

    #[test]
    fn only_a_single_final_voiced_stop_uses_the_shorter_closure() {
        let opts = Singing { balance: false, diction: true };
        let lines = read_lyrics("bed bet cab cap beds hide sheep sleep");
        for (i, syl) in lines.iter().enumerate() {
            let normal = syllable_plan(syl, BodyMix::MALE, &TUNE_DEFAULT);
            let new = singing_plan(syl, BodyMix::MALE, &TUNE_DEFAULT, opts);
            assert_eq!(new.nucleus.voiced_stop, i == 0 || i == 2);
            assert_eq!(new.normal.vowel_t0, normal.normal.vowel_t0);
            assert_eq!(new.compact.vowel_t0, normal.compact.vowel_t0);
            assert_eq!(new.normal.join_len < normal.normal.join_len, new.nucleus.voiced_stop);
        }
    }

    #[test]
    fn pronunciation_review_tracks_every_attack_and_flags_uncertain_words() {
        for input in ["quiet below close read twinklz qzx [ɹɛd]", "ti-ger ~ [twɪŋ.kəl] [si] /stəɹ/", ""] {
            let map = pronunciation(input);
            assert_eq!(map.lines().filter(|r| !r.starts_with('!')).count(), read_lyrics(input).len());
        }
        let map = pronunciation("quiet below close read twinklz qzx [ɹɛd]");
        for term in ["quiet 2/2", "weak", "also [kloʊs]", "also [ɹɛd]", "check spelling", "!qzx", "IPA   [ɹɛd]"] {
            assert!(map.contains(term), "{map}");
        }
    }

    #[test]
    fn backed_l_matches_the_explicit_phone_and_retains_score_cues() {
        let opt = Singing { balance: false, diction: true };
        for body in [BodyMix::MALE, BodyMix::FEMALE] {
            for pair in ["sleep [sɫip]", "slow /sɫoʊ/", "slips [sɫɪps]"] {
                let parts = read_lyrics(pair);
                assert_eq!(parts.len(), 2);
                let old = syllable_plan(&parts[0], body, &TUNE_DEFAULT);
                let word = singing_plan(&parts[0], body, &TUNE_DEFAULT, opt);
                let literal = singing_plan(&parts[1], body, &TUNE_DEFAULT, opt);
                for (a, b, c) in [(&word.normal, &literal.normal, &old.normal),
                                  (&word.compact, &literal.compact, &old.compact)] {
                    assert_eq!(format!("{:?}", a.on), format!("{:?}", b.on), "{pair}");
                    assert!(a.on.iter().any(|g| g.label_str() == "ɫ"));
                    assert_eq!(a.vowel_t0, c.vowel_t0);
                    assert_eq!(a.join_len, c.join_len);
                }
            }
        }
    }

    #[test]
    fn steady_o_matches_the_sung_ipa_without_moving_the_vowel() {
        let opt = Singing { balance: true, diction: true };
        for body in [BodyMix::MALE, BodyMix::FEMALE] {
            for phrase in ["Gold [gold] /goʊld/", "glow [glo] [gloʊ]"] {
                let parts = read_lyrics(phrase);
                assert_eq!(parts.len(), 3);
                let old = syllable_plan(&parts[0], body, &TUNE_DEFAULT);
                let plans: Vec<_> = parts.iter().map(|s| singing_plan(s, body, &TUNE_DEFAULT, opt)).collect();
                let gestures = |p: &Articulation| format!("{:?} {:?}", p.on, p.off);
                for compact in [false, true] {
                    let plan = |i: usize| if compact { &plans[i].compact } else { &plans[i].normal };
                    let classic = if compact { &old.compact } else { &old.normal };
                    assert_eq!(gestures(plan(0)), gestures(plan(1)), "{phrase}");
                    assert_eq!(gestures(plan(2)), gestures(classic), "{phrase}");
                    assert_eq!(plan(0).vowel_t0, classic.vowel_t0);
                    assert!(plan(0).join_len < classic.join_len);
                }
            }
        }
        for s in read_lyrics("glass Green grow goat glows cold old go goal [goʊld] /gloʊ/") {
            assert!(!steady_o(&s), "{}", s.syl.text);
        }
    }

    #[test]
    fn velars_preserve_the_beat_and_spare_clusters_and_explicit_ipa() {
        let opt = Singing { balance: false, diction: true };
        for body in [BodyMix::MALE, BodyMix::FEMALE] {
            for scale in [0.1, 1.0, 4.0] {
                let mut tune = TUNE_DEFAULT;
                tune[T_ONSET_LEN] = scale;
                for s in read_lyrics("goat coat go cold code key get gate geese gill kill ski grow crow grass slip sweep sheep right low [goʊt] /ki/ [slip]") {
                    let old = singing_plan(&s, body, &tune, Singing::default());
                    let new = singing_plan(&s, body, &tune, opt);
                    let word = s.syl.text.as_str();
                    for (a, b) in [(&new.normal, &old.normal), (&new.compact, &old.compact)] {
                        assert_eq!(a.vowel_t0, b.vowel_t0);
                        assert_eq!(a.breath_t0, b.breath_t0);
                        assert_eq!(a.join_len, b.join_len);
                        assert!(a.on.iter().all(|g| g.t1 > g.t0 && g.tag == Some(LYR_TAG)));
                        let pulse = a.on.iter().find(|g| g.label_str() == "prevoice");
                        assert_eq!(pulse.is_some(), matches!(word, "goat" | "go"));
                        if let Some(g) = pulse {
                            let stop = a.on.iter().find(|v| v.label_str() == "g" && v.targets.has(ArticKey::TbY)).unwrap();
                            assert!(g.t0 > stop.t0 && g.end() <= stop.t1 + 1e-10);
                            assert!(stop.targets.has(ArticKey::Velum));
                        } else if matches!(word, "coat" | "cold" | "code") {
                            let hiss = |x: &Articulation| *x.on.iter().find(|g| g.label_str() == "aspiration").unwrap();
                            assert!(hiss(a).t0 < hiss(b).t0 && hiss(a).t1 > hiss(b).t1);
                        } else if word == "[slip]" {
                            assert!(a.on.iter().any(|g| g.label_str() == "l"));
                        } else if word != "slip" {
                            assert_eq!(format!("{:?}", a.on), format!("{:?}", b.on), "{word}");
                        }
                    }
                }
            }
        }
    }
}
