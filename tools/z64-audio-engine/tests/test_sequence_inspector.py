"""Opt-in trace is observational: compare native PCM and layer ownership."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import run_task
import sfx_scan
import sequence_inspector as inspector


class SequenceInspectorTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.runner = run_task.prepare_runner("seq0")
        cls.catalog = sfx_scan.catalog()

    def compare(self, ident, seed=1, stop=0, room=0, profile=0):
        plain, rows, *_ = sfx_scan.probe(self.runner, ident, seed, stop, room, profile=profile)
        trace = []
        traced, observed, *_ = sfx_scan.probe(self.runner, ident, seed, stop, room, trace, profile, inspect=True)
        self.assertEqual(plain, traced)
        self.assertEqual(rows, observed)
        summary = inspector.summarize(trace, observed, room >> 10)
        self.assertEqual(summary["unmappedUpdates"], 0)
        return summary

    def test_dead_hand_and_spark(self):
        dead = self.compare(0x3900)["channels"]
        self.assertEqual(len(dead), 1)
        self.assertEqual([x["sources"] for x in dead[0]["layers"]],
                         [["SampleBank_0_SAMPLE_0_295_Off"], ["SampleBank_0_SAMPLE_0_266_Off"]])
        spark = self.compare(0x389A, stop=60, room=256)["channels"]
        layer = spark[0]["layers"][0]
        self.assertEqual(layer["sources"], ["SampleBank_0_SAMPLE_0_258_Off"])
        self.assertGreater(layer["noteCount"], 1)
        self.assertGreater(len({n["slot"] for n in layer["notes"]}), 1)
        self.assertTrue(any(op["args"] for op in layer["instructions"]["rows"]))
        self.assertGreater(layer["parameters"]["resamplingRate"][1], layer["parameters"]["resamplingRate"][0])
        self.assertIn("send", layer["parameters"])

    def test_random_seed_changes_observed_source(self):
        a = self.compare(0x6800, seed=1)["channels"][0]["layers"][0]
        b = self.compare(0x6800, seed=9)["channels"][0]["layers"][0]
        self.assertNotEqual(a["sources"], b["sources"])
        self.assertNotEqual(a["instructions"]["rows"], b["instructions"]["rows"])

    def test_synth_spec16_and_preset(self):
        synth = self.compare(0x4809, room=16 << 10)["channels"][0]["layers"][0]
        self.assertEqual(synth["sources"], ["wave-3"])
        result = self.compare(0x0800, stop=40, profile=4)
        self.assertGreater(sum(l["noteCount"] for c in result["channels"] for l in c["layers"]), 2)

    def test_bounded_and_silent(self):
        kwargs = dict(seed=1, spec=0, mix="dry", echo=0)
        spark = inspector.analyze(self.runner, self.catalog, 0x389A, **kwargs)
        self.assertTrue(spark["capped"])
        self.assertLessEqual(spark["duration"], inspector.HARD_LIMIT)
        self.assertEqual(spark["observedSources"], ["SampleBank_0_SAMPLE_0_258_Off"])
        silent = inspector.analyze(self.runner, self.catalog, 0x687C, **kwargs)
        self.assertEqual(silent["observedSources"], [])
        self.assertTrue(silent["finished"])
        with self.assertRaises(ValueError):
            inspector.analyze(self.runner, self.catalog, 123456, **kwargs)


if __name__ == "__main__":
    unittest.main()
