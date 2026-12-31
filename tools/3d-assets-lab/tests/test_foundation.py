import json
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import lab
from extractor.source import asset_inventory
from adapters.fast64 import import_with_profile


class FoundationTests(unittest.TestCase):
    def test_inventory(self):
        with tempfile.TemporaryDirectory() as directory:
            repo = Path(directory)
            asset = repo / "assets" / "objects" / "test"
            asset.mkdir(parents=True)
            (asset / "model.c").write_text(
                "// Gfx ignored[];\nVtx vertices[] = {};\nGfx display[] = {};\n"
                "/* FlexSkeletonHeader nope; */\nFlexSkeletonHeader skeleton = {};"
            )
            (asset / "model.h").write_text("extern Gfx display[];")
            (asset / "texture.png").touch()
            (asset / "anim.c").write_text("AnimationHeader testAnim = {};")
            report = asset_inventory(repo, "assets/objects/test")
            self.assertEqual({s["name"] for s in report["symbols"]},
                             {"vertices", "display", "skeleton", "testAnim"})
            display = next(s for s in report["symbols"] if s["name"] == "display")
            self.assertEqual(len(display["files"]), 2)
            self.assertEqual(len(report["files"]), 4)

    def test_inventory_rejects_escape(self):
        with tempfile.TemporaryDirectory() as directory:
            with self.assertRaises(ValueError):
                asset_inventory(Path(directory), "..")

    def test_lock(self):
        self.assertEqual((lab.ROOT / "requirements.txt").read_text().strip(),
                         "bpy==" + lab.LOCK["bpy"])
        self.assertRegex(lab.LOCK["fast64"]["commit"], r"^[0-9a-f]{40}$")

    def test_missing_environment(self):
        with tempfile.TemporaryDirectory() as directory:
            with patch.object(lab, "ENV", Path(directory)):
                with self.assertRaisesRegex(SystemExit, "Missing local Python"):
                    lab.probe(None)

    def test_profile_rejects_private_path(self):
        with self.assertRaisesRegex(ValueError, "Invalid scene path"):
            import_with_profile(None, {"scene_settings": {"__class__": 1}})


if __name__ == "__main__":
    unittest.main()
