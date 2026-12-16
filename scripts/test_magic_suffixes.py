"""Compile and exercise generated magic-suffix handling: python -m unittest scripts.test_magic_suffixes."""

import string
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class MagicSuffixTest(unittest.TestCase):
    def test_suffix_text_and_chaining(self):
        keymap = (ROOT / "qmk/keymap.c").read_text()
        generated = (ROOT / "qmk/generated.c").read_text()
        state = keymap[
            keymap.index("// Suffix state machine") : keymap.index(
                "static inline void tap_dot_space"
            )
        ]
        logic = generated[
            generated.index("static bool process_magic_suffix(") : generated.index(
                "static bool is_magic_keycode("
            )
        ]
        enum = ", ".join(f"KC_{letter.upper()}='{letter}'" for letter in string.ascii_lowercase)
        harness = f'''
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
enum {{ {enum}, KC_BSPC=8, KC_SPC=' ', KC_QUES='?', KC_QUOTE=39, KC_COMMA=',' }};
enum {{ MAGIC_A=100, MAGIC_B, MAGIC_C, MAGIC_D, MAGIC_E, MAGIC_F, MAGIC_G,
 MAGIC_H, MAGIC_I, MAGIC_J, MAGIC_K }};
static char text[256]; static unsigned n;
static void tap_code16(uint16_t k) {{ if (k == KC_BSPC) {{ if (n) text[--n]='\\0'; }} else {{ text[n++]=(char)k; text[n]='\\0'; }} }}
static bool process_magic_cycle_next(void) {{ return false; }}
'''
        harness += state + logic + r'''
static void suffix(uint16_t magic, uint8_t ending, const char *input, const char *expected) {
 strcpy(text,input); n=strlen(text); set_suffix_state(0); set_magic_ending(ending);
 assert(process_magic_suffix(magic)); assert(strcmp(text,expected)==0);
}
int main(void) {
 suffix(MAGIC_E,'y'|SUFFIX_SPECIAL_ENDING,"reply ","replies ");
 suffix(MAGIC_A,'y'|SUFFIX_SPECIAL_ENDING,"reply ","replied ");
 suffix(MAGIC_A,'y'|SUFFIX_SPECIAL_ENDING,"apply ","applied ");
 suffix(MAGIC_A,'y',"play ","played ");
 suffix(MAGIC_E,'y',"play ","plays ");
 suffix(MAGIC_K,'e'|SUFFIX_SPECIAL_ENDING,"possible ","possibly ");
 suffix(MAGIC_E,'s',"address ","addresses ");
 suffix(MAGIC_E,'x',"box ","boxes ");
 suffix(MAGIC_E,'h'|SUFFIX_SPECIAL_ENDING,"wash ","washes ");
 suffix(MAGIC_E,'h'|SUFFIX_SPECIAL_ENDING,"church ","churches ");
 suffix(MAGIC_E,'h',"path ","paths ");
 suffix(MAGIC_A,'e',"merge ","merged ");
 strcpy(text,"possible "); n=strlen(text); set_suffix_state(0);
 set_magic_ending('e'|SUFFIX_SPECIAL_ENDING); assert(process_magic_suffix(MAGIC_K));
 assert(process_magic_suffix(MAGIC_E));
 assert(strcmp(text,"possiblies ")==0);
 return 0;
}
'''
        with tempfile.TemporaryDirectory() as directory:
            source = Path(directory) / "test.c"
            binary = Path(directory) / "test"
            source.write_text(harness)
            subprocess.run(
                ["cc", "-std=c99", "-Wall", "-Wextra", str(source), "-o", str(binary)],
                check=True,
            )
            subprocess.run([str(binary)], check=True)


if __name__ == "__main__":
    unittest.main()
