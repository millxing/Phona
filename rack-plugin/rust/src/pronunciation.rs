//! Build the menu and the score helper's pronunciation report off the audio thread.
use super::*;
use std::cell::RefCell;
use std::ffi::CString;
use std::fmt::Write;

// EnglishG2P does not expose lookup misses. Keep just the spellings, indexed
// once from the exact embedded dictionary used to sing the words.
pub(super) struct Dictionary {
    pub reader: EnglishG2P,
    names: String,
    starts: Vec<u32>,
}

impl Dictionary {
    pub fn new(text: &str) -> Self {
        let mut reader = EnglishG2P::new();
        reader.load_dict(text);
        let mut words: Vec<_> = text.lines().filter_map(|l| l.split_once('\t').map(|p| p.0)).collect();
        words.sort_unstable();
        let mut names = String::new();
        let mut starts = vec![0];
        for word in words {
            names.push_str(word);
            starts.push(names.len() as u32);
        }
        Self { reader, names, starts }
    }

    fn contains(&self, word: &str) -> bool {
        let mut lo = 0;
        let mut hi = self.starts.len() - 1;
        while lo < hi {
            let mid = (lo + hi) / 2;
            let item = &self.names[self.starts[mid] as usize..self.starts[mid + 1] as usize];
            match item.cmp(word) {
                std::cmp::Ordering::Equal => return true,
                std::cmp::Ordering::Less => lo = mid + 1,
                std::cmp::Ordering::Greater => hi = mid,
            }
        }
        false
    }
}

fn alternative(word: &str) -> Option<&'static str> {
    match word {
        "read" => Some("[ɹɛd]"),
        "close" => Some("[kloʊs]"),
        "lead" => Some("[lɛd]"),
        "live" => Some("[laɪv]"),
        "wind" => Some("[waɪnd]"),
        "wound" => Some("[waʊnd]"),
        _ => None,
    }
}

fn sounds(s: &Sung) -> String {
    let mut ipa = String::new();
    for c in &s.syl.onset { ipa.push_str(&c.ipa); }
    ipa.push_str(&s.syl.nucleus.ipa);
    if let Some(v) = &s.glide { ipa.push_str(v); }
    for c in &s.syl.coda { ipa.push_str(&c.ipa); }
    ipa
}

// One line per gate. A leading ! is a warning without a gate, for instance
// when spelling rules find no singable vowel. A ? flags a gate to check.
pub fn pronunciation(text: &str) -> String {
    chimera::phonetics::planner::init();
    let messages = RefCell::new(String::new());
    let rows = sung_lyrics(text, &|word, reduce| {
        let segs = english_word(word, reduce);
        if !segs.iter().any(|p| is_vowel(&p.ipa, BodyMix::MALE)) {
            let _ = writeln!(messages.borrow_mut(), "!{word} has no vowel. No gate assigned.");
        }
        segs
    });
    let mut out = messages.into_inner();
    let mut first = 0;
    for (i, s) in rows.iter().enumerate() {
        let ipa = s.syl.text.starts_with('[');
        if !s.syl.word_end && !ipa && i+1 < rows.len() { continue; }
        let group = &rows[first..=i];
        let word: String = group.iter().map(|x| x.syl.text.as_str()).filter(|t| *t != "~").collect();
        let lower = word.to_ascii_lowercase();
        let key = lower.trim_matches('\'');
        let mut hint = String::new();
        if !ipa && key.is_ascii() && !key.is_empty() {
            if let Some(alt) = alternative(key) {
                hint = format!("   also {alt}");
            } else if sung_syllable(key).is_none() && !dictionary().contains(key) {
                hint = "   check spelling".to_string();
            }
        }
        for (n, part) in group.iter().enumerate() {
            let count = if group.len() > 1 { format!(" {}/{}", n+1, group.len()) } else { String::new() };
            let stress = match part.syl.nucleus.stress {
                Some(0) => "   weak",
                Some(1) if group.len() > 1 => "   stressed",
                Some(2) => "   secondary",
                _ => "",
            };
            let name = if ipa { "IPA" } else { &word };
            let flag = if hint.is_empty() { ' ' } else { '?' };
            let _ = writeln!(out, "{flag}{name}{count}   [{}]{stress}{hint}", sounds(part));
        }
        first = i+1;
    }
    out
}

#[no_mangle]
pub extern "C" fn chim_lyrics_preview(text: *const c_char) -> *mut c_char {
    if text.is_null() { return std::ptr::null_mut(); }
    catch_unwind(|| {
        let words = unsafe { CStr::from_ptr(text) }.to_string_lossy();
        CString::new(pronunciation(&words)).map_or(std::ptr::null_mut(), CString::into_raw)
    }).unwrap_or(std::ptr::null_mut())
}

#[no_mangle]
pub extern "C" fn chim_lyrics_preview_free(text: *mut c_char) {
    if !text.is_null() { unsafe { drop(CString::from_raw(text)) }; }
}
