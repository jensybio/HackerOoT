"""Schema and timing checks without the microcode runner."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from timeline import render, schedule


class Timeline(unittest.TestCase):
    def test_schedule(self):
        self.assertEqual(schedule(0, 32000), 0)
        self.assertEqual(schedule(.0055, 32000), 1)
        self.assertEqual(schedule(.0056, 32000), 2)
        self.assertEqual(schedule(.51, 32000), 90)

    def test_invalid(self):
        for event in (dict(start=-1), dict(start=float("nan")), dict(stop=0),
                      dict(loop=True), dict(envelope="jump"), dict(pan=0.5),
                      dict(stopMode="bad"), dict(stop=.2, envelope="flat"),
                      dict(start=.99999), dict(unknown=0)):
            with self.subTest(event=event), self.assertRaises(ValueError):
                render(None, [("sample", {"count": 0})],
                       dict(duration=1, voices=[dict(effect=0, **event)]))


if __name__ == "__main__":
    unittest.main()
