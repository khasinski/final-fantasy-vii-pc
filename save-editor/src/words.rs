//! Language switching (English and Polish). English strings live in code; Polish lives in `src/words/pl.rs`.

mod pl;

use std::collections::HashMap;
use std::sync::atomic::{AtomicUsize, Ordering};
use std::sync::OnceLock;

pub const LANGUAGES: [&str; 2] = ["English", "Polski"];
const CODES: [&str; 2] = ["en", "pl"];

static CHOSEN: AtomicUsize = AtomicUsize::new(0);

fn polish() -> &'static HashMap<&'static str, &'static str> {
    static MAP: OnceLock<HashMap<&'static str, &'static str>> = OnceLock::new();
    MAP.get_or_init(|| pl::WORDS.iter().copied().collect())
}

pub fn init_from_system() {
    if let Some(loc) = sys_locale::get_locale() {
        if let Some(idx) = from_code(&loc) {
            set_language(idx);
        }
    }
}

pub fn language() -> usize {
    CHOSEN.load(Ordering::Relaxed)
}

pub fn set_language(i: usize) {
    CHOSEN.store(i.min(LANGUAGES.len() - 1), Ordering::Relaxed);
}

pub fn from_code(code: &str) -> Option<usize> {
    CODES.iter().position(|c| code.to_ascii_lowercase().starts_with(c))
}

pub fn tr(s: &str) -> &str {
    if language() == 0 || s.is_empty() {
        return s;
    }
    polish().get(s).copied().unwrap_or(s)
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn no_duplicate_polish_keys() {
        assert_eq!(polish().len(), pl::WORDS.len(), "duplicate translation key in pl.rs");
    }
}
