import unittest

from extractor.animation_banks import actor_numbers


class Numbering(unittest.TestCase):
    def test_duplicates_gaps_and_comments(self):
        code = """static AnimationInfo sAnimationInfo[] = {
            /* 0 */ { &idle, 1, 0 }, { &skipped, 1, 0 },
            { &laugh, 1, 0 }, { &idle, 1, -8 },
        };"""
        self.assertEqual(actor_numbers(code, {"idle", "laugh"}), {"idle": [0, 3], "laugh": [2]})

    def test_ambiguous_or_unsupported_tables(self):
        entries = "AnimationHeader* a[] = { NULL, &pause };"
        self.assertEqual(actor_numbers(entries, {"pause"}), {"pause": [1]})
        self.assertEqual(actor_numbers(entries + " AnimationHeader* b[]={ &pause };", {"pause"}), {})
        self.assertEqual(actor_numbers("AnimationInfo a[]={ MACRO(X), {&pause, 0} };", {"pause"}), {})
