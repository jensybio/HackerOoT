import json
from pathlib import Path
import tempfile
import unittest
import struct
from types import SimpleNamespace
from unittest.mock import patch, Mock

import lab
from extractor.source import asset_inventory
from adapters.fast64 import import_with_profile, reference_profile, configure_oot
from probe_worker import inspect_glb, export_glb, record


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


    def test_reference_profile(self):
        profile = reference_profile(Path("/reference"))
        settings = profile["scene_settings"]
        self.assertEqual(next(iter(settings)), "gameEditorMode")
        self.assertEqual(settings["gameEditorMode"], "OOT")
        self.assertEqual(settings["fast64.oot.oot_decomp_path"], "/reference")
        self.assertEqual(settings["fast64.oot.skeletonImportSettings.folder"], "object_zoraban_girl")
        self.assertFalse(settings["fast64.oot.skeletonImportSettings.import_animations"])

    def test_oot_initialization_order(self):
        class Scene:
            gameEditorMode = "SM64"
            fast64 = SimpleNamespace(oot=SimpleNamespace(oot_decomp_path=None))

            @property
            def ootDecompPath(self):
                assert self.gameEditorMode == "OOT"
                return self.fast64.oot.oot_decomp_path

        bpy = SimpleNamespace(context=SimpleNamespace(scene=Scene()))
        result = configure_oot(bpy, Path("/reference"))
        self.assertEqual(result, {"game": "OOT", "decomp_path": "/reference"})

    @staticmethod
    def write_glb(path, skin=True):
        # Synthetic JSON fixture for structural inspection, not a rendered asset.
        attrs = {"POSITION": 0}
        if skin:
            attrs.update({"JOINTS_0": 0, "WEIGHTS_0": 0})
        data = {"asset": {"version": "2.0"}, "accessors": [{"count": 3}],
                "meshes": [{"primitives": [{"attributes": attrs}]}],
                "nodes": [{"mesh": 0, **({"skin": 0} if skin else {})}]}
        if skin:
            data["skins"] = [{"joints": [0, 1]}]
        payload = json.dumps(data).encode()
        payload += b" " * (-len(payload) % 4)
        path.write_bytes(struct.pack("<4sII", b"glTF", 2, 20 + len(payload))
                         + struct.pack("<I4s", len(payload), b"JSON") + payload)

    def test_glb_metrics(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "test.glb"
            self.write_glb(path)
            metrics = inspect_glb(path)
            self.assertEqual(metrics["triangles"], 1)
            self.assertEqual(metrics["joints_per_skin"], [2])
            self.assertEqual(metrics["skinned_primitives"], 1)
            path.write_bytes(b"bad")
            with self.assertRaises((ValueError, struct.error)):
                inspect_glb(path)

    def test_geometry_export_skips_materials(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "test.glb"
            slots = Mock()
            def gltf(**kwargs):
                self.assertEqual(kwargs["export_materials"], "NONE")
                self.assertTrue(kwargs["export_skins"])
                self.assertFalse(kwargs["export_animations"])
                slots.clear.assert_called_once()
                self.write_glb(Path(kwargs["filepath"]))
                return {"FINISHED"}
            bpy = SimpleNamespace(context=SimpleNamespace(scene=SimpleNamespace(
                objects=[SimpleNamespace(type="MESH", data=SimpleNamespace(materials=slots))])),
                ops=SimpleNamespace(export_scene=SimpleNamespace(gltf=gltf)))
            result = export_glb(bpy, path, {"triangles": 1, "armatures": 1})
            self.assertEqual(result["skins"], 1)
            self.assertTrue(path.exists())
            self.assertFalse(path.with_name("test.partial.glb").exists())

    def test_timing_report(self):
        with tempfile.TemporaryDirectory() as directory:
            report = {"stages": {}}
            path = Path(directory) / "probe.json"
            with patch("probe_worker.REPORT", path):
                self.assertTrue(record(report, "unit", lambda: 7))
                self.assertFalse(record(report, "fail", lambda: 1 / 0))
            result = json.loads(path.read_text())
            self.assertEqual(result["stages"]["unit"]["result"], 7)
            self.assertGreaterEqual(result["stages"]["unit"]["seconds"], 0)
            self.assertEqual(result["stages"]["fail"]["status"], "fail")


if __name__ == "__main__":
    unittest.main()
