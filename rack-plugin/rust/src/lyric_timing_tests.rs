use super::*;
use std::ffi::CString;

struct Singer {
    voice: *mut ChimVoice,
    lyrics: *mut ChimLyrics,
    rate: f64,
}

impl Singer {
    fn new(rate: f64, words: &str) -> Self {
        let text = CString::new(words).unwrap();
        let lyrics = chim_lyrics_new(text.as_ptr(), 0.0, std::ptr::null());
        let voice = chim_new_eco(rate, 0.0, 0.0, 1);
        assert!(!voice.is_null() && !lyrics.is_null());
        chim_set_lyrics(voice, 1);
        Self { voice, lyrics, rate }
    }

    fn state(&self) -> &ChimVoice {
        unsafe { &*self.voice }
    }

    fn on(&mut self, i: usize, connected: bool) {
        chim_note_on_timed(self.voice, self.lyrics, i, connected as i32);
        assert_eq!(self.state().lyr_held.as_ref().unwrap().index, i);
    }

    fn run(&mut self, gate: f64, seconds: f64) -> Vec<f32> {
        let p = ChimParams {
            f0: 196.0, pressure: 8.0, breathiness: 0.2, tension: 0.5, brightness: 0.3,
            roughness: 0.1, vib_depth: 0.0, vib_rate: 5.5, vowel: 2.0, gate, glide: 0.06,
            fry: 0.0, velum: -0.15, larynx: 0.0, ventricular: 0.0,
        };
        let mut out = vec![0.0; (seconds * self.rate).round() as usize];
        for block in out.chunks_mut(16) {
            chim_set(self.voice, &p);
            chim_render(self.voice, block.as_mut_ptr(), block.len());
        }
        assert!(!self.state().dead && out.iter().all(|s| s.is_finite()));
        out
    }
}

impl Drop for Singer {
    fn drop(&mut self) {
        chim_set_lyrics(self.voice, 0);
        chim_lyrics_free(self.lyrics);
        chim_free(self.voice);
    }
}

#[test]
fn isolated_triggers_and_holds_keep_the_classic_audio_including_the_tail() {
    let sing = |connected| {
        let mut s = Singer::new(48000.0, "dum light steps");
        let mut audio = Vec::new();
        for (i, length) in [0.001, 0.200, 0.800].into_iter().enumerate() {
            s.on(i, connected);
            audio.extend(s.run(1.0, length));
            chim_note_off(s.voice);
            audio.extend(s.run(0.0, 0.900));
        }
        audio
    };
    let classic = sing(false);
    let connected = sing(true);
    assert!(classic.iter().any(|x| x.abs() > 0.05));
    assert!(classic == connected, "first difference at sample {:?}",
        classic.iter().zip(&connected).position(|(a, b)| a != b));
}

#[test]
fn the_next_gate_releases_only_the_breath() {
    let mut s = Singer::new(48000.0, "light ee");
    s.on(0, true);
    s.run(1.0, 0.4);
    chim_note_off(s.voice);
    let score = s.state().engine.score();
    assert!(score.gestures().iter().any(|g| g.tag == Some(EXHALE_TAG)));
    assert!(s.state().lyr_join_end < s.state().lyr_tail_end);
    let endings: Vec<_> = score.gestures().iter()
        .filter(|g| g.tag != Some(EXHALE_TAG) && g.t1 > s.state().engine.clock())
        .map(|g| (g.label_str().to_owned(), g.t0, g.t1)).collect();
    assert!(endings.iter().any(|(label, _, _)| label == "t"));
    s.on(1, true);
    let gestures = s.state().engine.score().gestures();
    assert!(gestures.iter().all(|g| g.tag != Some(EXHALE_TAG)));
    for (label, start, end) in endings {
        assert!(gestures.iter().any(|g| g.label_str() == label && g.t0 == start && g.t1 == end));
    }
}

#[test]
fn an_exhale_already_in_progress_fades_from_the_new_gate() {
    let mut s = Singer::new(48000.0, "moon ee");
    s.on(0, true);
    s.run(1.0, 0.4);
    chim_note_off(s.voice);
    let breath = *s.state().engine.score().gestures().iter()
        .find(|g| g.tag == Some(EXHALE_TAG)).unwrap();
    s.run(0.0, (breath.t0 + breath.t1) * 0.5 - s.state().engine.clock());
    let now = s.state().engine.clock();
    assert!(breath.t0 < now && now < breath.t1);
    s.on(1, true);
    let fading = s.state().engine.score().gestures().iter()
        .find(|g| g.tag == Some(EXHALE_TAG)).unwrap();
    assert_eq!(fading.t1, now);
    assert!(fading.ramp_out > 0.0 && fading.ramp_out == breath.ramp_out);
}

#[test]
fn gate_spacing_is_local_and_reset_forgets_it() {
    for rate in [44100.0, 48000.0, 96000.0] {
        let mut s = Singer::new(rate, "black cats sleep on warm stone steps");
        let spacings = [0.375, 0.375, 0.375, 0.250, 0.250, 0.214, 0.214, 0.214, 0.500, 0.500, 0.333, 0.250, 0.250, 0.250];
        let mut saw_overlap = false;
        for (i, &interval) in spacings.iter().enumerate() {
            let old_ready = s.state().lyr_vowel_ready;
            let now = s.state().engine.clock();
            let elapsed = s.state().lyr_last_on.map(|last| now - last);
            s.on(i % 7, true);
            let v = s.state();
            if old_ready > now {
                // A long cluster such as "steps" at 214 ms needs the protected
                // overlap. Verify that the outgoing note gets that time.
                let release = old_ready.min(now + 0.040);
                assert!(v.engine.score().gestures().iter().any(|g|
                    g.tag == Some(LYR_TAG) && (g.t1 - release).abs() < 1e-6));
                saw_overlap = true;
            }
            if let Some(previous) = elapsed {
                // The engine advances its gesture clock every 64 output samples.
                assert!((previous - spacings[i - 1]).abs() <= 65.0 / rate);
                assert_eq!(v.lyr_held.as_ref().unwrap().compact, previous < COMPACT_INTERVAL);
                // Reserve 50 ms inside the note when the onset fits. If the
                // consonants alone take longer, add no wait at all.
                let plans = unsafe { &*s.lyrics };
                let plan = &plans.syl[i % 7];
                let art = if v.lyr_held.as_ref().unwrap().compact { &plan.compact } else { &plan.normal };
                let wait = v.lyr_start - art.breath_t0 - now;
                assert!(wait >= -1e-6 && wait <= (previous - art.vowel_t0 - 0.050).max(0.0) + 0.0001,
                    "rate {rate}, gate {i}, wait {wait}, spacing {previous}, onset {}, time {now}", art.vowel_t0);
                assert!(v.lyr_vowel_ready - now <= previous + 0.0401);
            }
            s.run(1.0, 0.001);
            chim_note_off(s.voice);
            s.run(0.0, interval - 0.001);
        }
        assert!(saw_overlap);
        assert_eq!(s.state().engine.score().dropped, 0);
        chim_set_lyrics(s.voice, 0);
        chim_set_lyrics(s.voice, 1);
        s.on(0, true);
        assert!(!s.state().lyr_held.as_ref().unwrap().compact);
        assert_eq!(s.state().lyr_tail_end, 0.0);
    }
}
