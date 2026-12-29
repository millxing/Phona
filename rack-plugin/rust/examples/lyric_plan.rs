//! Offline input to tools/phona-score. One tab-delimited row per sung syllable.
use chimera::anatomy::human::BodyMix;
use chimera_rack::score_syllables_with_diction;
use std::io::{self, Read};

fn main() {
    let mut text = String::new();
    io::stdin().read_to_string(&mut text).unwrap();
    if std::env::args().nth(1).as_deref() == Some("--map") {
        print!("{}", chimera_rack::pronunciation(&text));
        return;
    }
    let female: f64 = std::env::args().nth(1).unwrap_or_else(|| "0".into()).parse().unwrap();
    let diction = std::env::args().nth(2).as_deref() == Some("--diction");
    for (s, t) in score_syllables_with_diction(&text, BodyMix::new(female.clamp(0.0, 1.0), 0.0), diction) {
        println!("{}\t{}\t{}\t{}\t{}\t{}", s.text, t[0], t[1], t[2], t[3], s.nucleus.stress.unwrap_or(0));
    }
}
