//! FF7 PlayStation/PC text encoding (0x00 = space, 0x01..0x5E = ASCII '!'..'~', 0xFF = terminator).

/// Decodes an FF7-encoded byte buffer (terminated by 0xFF) into a UTF-8 string.
pub fn decode_ff7_text(bytes: &[u8]) -> String {
    let mut out = String::new();
    for &b in bytes {
        if b == 0xFF {
            break;
        }
        let ch = match b {
            0x00..=0x5E => (b + 0x20) as char,
            0x60 => 'Ä',
            0x61 => 'Á',
            0x62 => 'Ç',
            0x63 => 'É',
            0x64 => 'Ñ',
            0x65 => 'Ö',
            0x66 => 'Ü',
            0x67 => 'á',
            0x68 => 'à',
            0x69 => 'â',
            0x6A => 'ä',
            0x6B => 'ã',
            0x6C => 'å',
            0x6D => 'ç',
            0x6E => 'é',
            0x6F => 'è',
            0x70 => 'ê',
            0x71 => 'ë',
            0x72 => 'í',
            0x73 => 'ì',
            0x74 => 'î',
            0x75 => 'ï',
            0x76 => 'ñ',
            0x77 => 'ó',
            0x78 => 'ò',
            0x79 => 'ô',
            0x7A => 'ö',
            0x7B => 'õ',
            0x7C => 'ú',
            0x7D => 'ù',
            0x7E => 'û',
            0x7F => 'ü',
            _ => '?',
        };
        out.push(ch);
    }
    out.trim_end().to_owned()
}

/// Encodes a UTF-8 string into a fixed-length FF7 text buffer, padded with 0xFF.
pub fn encode_ff7_text(text: &str, len: usize) -> Vec<u8> {
    let mut out = vec![0xFFu8; len];
    let max_chars = len.saturating_sub(1);
    for (i, ch) in text.chars().take(max_chars).enumerate() {
        let code = match ch {
            ' '..='~' => (ch as u8) - 0x20,
            'Ä' => 0x60,
            'Á' => 0x61,
            'Ç' => 0x62,
            'É' => 0x63,
            'Ñ' => 0x64,
            'Ö' => 0x65,
            'Ü' => 0x66,
            'á' => 0x67,
            'à' => 0x68,
            'â' => 0x69,
            'ä' => 0x6A,
            'ã' => 0x6B,
            'å' => 0x6C,
            'ç' => 0x6D,
            'é' => 0x6E,
            'è' => 0x6F,
            'ê' => 0x70,
            'ë' => 0x71,
            'í' => 0x72,
            'ì' => 0x73,
            'î' => 0x74,
            'ï' => 0x75,
            'ñ' => 0x76,
            'ó' => 0x77,
            'ò' => 0x78,
            'ô' => 0x79,
            'ö' => 0x7A,
            'õ' => 0x7B,
            'ú' => 0x7C,
            'ù' => 0x7D,
            'û' => 0x7E,
            'ü' => 0x7F,
            _ => 0x00,
        };
        out[i] = code;
    }
    out
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn roundtrip_ascii_and_accents() {
        let enc = encode_ff7_text("Cloud", 12);
        assert_eq!(&enc[..6], &[0x23, 0x4C, 0x4F, 0x55, 0x44, 0xFF]);
        assert_eq!(decode_ff7_text(&enc), "Cloud");

        let enc2 = encode_ff7_text("Midgar Café", 16);
        assert_eq!(decode_ff7_text(&enc2), "Midgar Café");
    }
}
