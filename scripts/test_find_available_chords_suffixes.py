"""Run with: uv run --with wordfreq python -m unittest scripts.test_find_available_chords_suffixes"""

import unittest

from scripts.find_available_chords import construct_magic_suffix_output


class MagicSuffixRulesTest(unittest.TestCase):
    def test_shortcut_rewrites(self):
        cases = {
            ("try", "s"): "tries",
            ("try", "ed"): "tried",
            ("wash", "s"): "washes",
            ("box", "s"): "boxes",
            ("church", "s"): "churches",
            ("cuddle", "ly"): "cuddly",
            ("make", "ed"): "maked",
            ("bake", "ed"): "baked",
            ("reply", "s"): "replies",
            ("apply", "ed"): "applied",
            ("possible", "ly"): "possibly",
            ("address", "s"): "addresses",
            ("play", "s"): "plays",
            ("x'y", "s"): "x'ys",
            ("a1y", "s"): "a1ys",
        }
        for (base, suffix), expected in cases.items():
            with self.subTest(base=base, suffix=suffix):
                self.assertEqual(construct_magic_suffix_output(base, suffix), expected)

if __name__ == "__main__":
    unittest.main()
