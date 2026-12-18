//! Prints the IPA symbols that Phona can sing (a sound for the male and the female body).
//!   cargo run --release --example ipa_symbols
use chimera::anatomy::human::BodyMix;
use chimera::phonetics::inventory::phoneme;
use chimera::phonetics::ipa::known_ipa_symbols;
use chimera::phonetics::planner::{diphthong_parts, is_vowel};
fn main() {
    let (mut v, mut d, mut c, mut no) = (vec![], vec![], vec![], vec![]);
    for s in known_ipa_symbols() {
        let vm = is_vowel(s, BodyMix::MALE);
        let vf = is_vowel(s, BodyMix::FEMALE);
        let cm = phoneme(s, BodyMix::MALE).is_some();
        let cf = phoneme(s, BodyMix::FEMALE).is_some();
        if vm && vf { if diphthong_parts(s).is_some() || s.chars().count() > 1 { d.push(s) } else { v.push(s) } }
        else if cm && cf { c.push(s) }
        else { no.push(format!("{s}(vm{} vf{} cm{} cf{})", vm as u8, vf as u8, cm as u8, cf as u8)) }
    }
    println!("vowels: {}\ndiphthongs: {}\nconsonants: {}\nno sound: {}", v.join(" "), d.join(" "), c.join(" "), no.join(" "));
}
