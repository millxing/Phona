//! Offline reference for a monophonic melody. Stdin starts with the lyrics,
//! followed by rows of MIDI pitch, start seconds, held seconds, phrase end (0/1).
//! Output is raw little-endian mono f32, 48 kHz. No Rack or V/OCT processing.
use chimera::anatomy::human::BodyMix;
use chimera::engine::{Engine, MAX_SCHEDULE};
use chimera::phonetics::sing::{plan_song, SongOptions, SungNote};
use chimera::voice::human_voice::SourcePatch;
use chimera_rack::score_syllables;
use std::io::{self, BufRead, Write};

fn main() {
    let body = BodyMix::MALE;
    let mut lines = io::stdin().lock().lines();
    let lyrics = lines.next().unwrap().unwrap();
    let mut syllables = score_syllables(&lyrics, body).into_iter();
    let mut engine = Engine::new_with(48000.0, true);
    engine.set_body(body);
    engine.set_source(&SourcePatch { pressure: Some(8.0), ..Default::default() });
    engine.voice_mut().limiter = true;
    let mut notes = Vec::new();
    let mut start = 0.0;
    let mut end = 0.0;
    for row in lines {
        let r: Vec<f64> = row.unwrap().split_whitespace().map(|v| v.parse().unwrap()).collect();
        let (mut syl, _) = syllables.next().expect("more notes than syllables");
        syl.phrase_end = false;
        if notes.is_empty() { start = r[1]; }
        notes.push(SungNote { midi: r[0], beats: r[2], syl });
        if r[3] != 0.0 {
            let p = plan_song(&notes, &SongOptions { body, bpm: 60.0, t0: start, vibrato: 0.0 });
            assert!(p.gestures.len() <= MAX_SCHEDULE);
            engine.schedule(&p.gestures, 0.0, false);
            end = r[1] + r[2];
            notes.clear();
        }
    }
    assert!(notes.is_empty() && syllables.next().is_none() && engine.score().dropped == 0);
    let mut audio = vec![0.0; ((end + 0.9) * 48000.0) as usize];
    engine.render(&mut audio);
    let mut out = io::BufWriter::new(io::stdout().lock());
    for x in audio { out.write_all(&x.to_le_bytes()).unwrap(); }
}
