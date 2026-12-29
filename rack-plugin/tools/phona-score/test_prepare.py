"""Integration tests using the same Songz and Phona planners as the utility."""
import unittest

from prepare import prepare


SOURCE = """tempo 120
note voice out 1 len 80%
section verse 1 bar play voice
section nextline 1 bar tempo 160 play voice
voice verse = | . G3 A3 C4 |
voice nextline = | . G3 - C4 |
"""


class CueTests(unittest.TestCase):
    def test_early_onsets_ties_tempo_and_refresh(self):
        first, cues = prepare(SOURCE, "ee see street blue skies")
        self.assertEqual(len(cues), 5)
        self.assertEqual([c["beat"] for c in cues], [.5, 1., 1.5, 2.375, 3.125])
        lead = [c["beat"] - c["start"] for c in cues]
        self.assertTrue(lead[0] < lead[1] < lead[2])
        self.assertIn("shift -75", first)
        self.assertEqual(first, prepare(first, "ee see street blue skies")[0])
        self.assertTrue(all(a["stop"] < b["start"] for a, b in zip(cues, cues[1:])))
        self.assertTrue(cues[-1]["compact"])
        self.assertFalse(cues[0]["compact"])

    def test_melisma_preserves_later_addresses(self):
        _, cues = prepare(SOURCE, "hold the light", carry={2, 3})
        self.assertEqual([c["note"] for c in cues], [1, 4, 5])
        self.assertGreater(cues[0]["stop"], 1.5)
        self.assertLess(cues[0]["stop"], cues[1]["start"])

    def test_stress_retains_the_pitch_grid(self):
        words = "away below [mi]"
        _, basic = prepare(SOURCE, words)
        _, marked = prepare(SOURCE, words, stress=True)
        self.assertEqual([c["weak"] for c in marked], [True, False, True, False, False])
        for old, new in zip(basic, marked):
            self.assertEqual((old["beat"], old["start"]), (new["beat"], new["start"]))
            self.assertGreaterEqual(new["stop"] - new["beat"], .05)
            self.assertLessEqual(new["stop"], old["stop"])
            if not new["weak"]:
                self.assertEqual(old["stop"], new["stop"])
        self.assertLess(marked[0]["stop"], basic[0]["stop"])

    def test_weak_vowel_over_several_notes_keeps_its_full_duration(self):
        words = "away blue skies"
        _, basic = prepare(SOURCE, words, carry={2})
        _, marked = prepare(SOURCE, words, carry={2}, stress=True)
        self.assertTrue(marked[0]["weak"])
        self.assertEqual(marked[0], basic[0])

    def test_diction_reserves_space_for_final_clusters(self):
        source = """tempo 96
note voice out 1 len 89%
section verse 1 bar play voice
voice verse = | . B3 - A3 - D4 - - |
"""
        original, basic = prepare(source, "Gold lights glow")
        text, sung = prepare(source, "Gold lights glow", diction=True)
        self.assertEqual([c["beat"] for c in sung], [c["beat"] for c in basic])
        self.assertEqual([c["compact"] for c in sung], [False, False, True])
        self.assertAlmostEqual(sung[1]["start"] - sung[0]["stop"], .22, delta=.005)
        self.assertAlmostEqual(sung[2]["start"] - sung[1]["stop"], .30, delta=.005)
        self.assertEqual(sung[2]["tail"], 0.)
        self.assertGreater(basic[2]["tail"], .1)
        self.assertTrue(all(c["stop"] - c["beat"] >= .14 for c in sung))
        self.assertEqual(text, prepare(text, "Gold lights glow", diction=True)[0])
        self.assertEqual(original, prepare(text, "Gold lights glow")[0])
        _, literal = prepare(source, "[goʊld] lights [gloʊ]", diction=True)
        self.assertGreater(literal[2]["tail"], .1)

    def test_diction_keeps_a_carried_vowel_across_pitch_changes(self):
        words = "lights sea blue skies"
        _, basic = prepare(SOURCE, words, carry={2})
        _, sung = prepare(SOURCE, words, carry={2}, diction=True)
        self.assertEqual(sung[0]["stop"], basic[0]["stop"])
        self.assertGreater(sung[0]["stop"], 1.)

    def test_reject_ambiguous_input(self):
        for source, words, kwargs in [
            (SOURCE, "one two", {}),
            (SOURCE, "one two three four five", {"carry": {1}}),
            (SOURCE, "one two three four five", {"out": 2}),
            (SOURCE.replace(". G3 A3", "G3 . A3"), "one two three four five", {}),
            (SOURCE.replace("A3", "A3+C4"), "one two three four five", {}),
            (SOURCE + "# BEGIN PHONA CUES\n", "one two three four five", {}),
        ]:
            with self.subTest(source=source, words=words, kwargs=kwargs):
                with self.assertRaises(ValueError):
                    prepare(source, words, **kwargs)

    def test_multisyllable_ipa_and_repeated_form(self):
        text = "note voice out 1\nsection verse 1 bar play voice\nform verse verse\nvoice = | . C4 G3 . |\n"
        _, cues = prepare(text, "across [la] [si]")
        self.assertEqual([c["index"] for c in cues], [1, 2, 3, 4])
        self.assertEqual(cues[-1]["word"], "[si]")


if __name__ == "__main__":
    unittest.main()
