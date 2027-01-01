"""Static import contracts without a ROM or Blender installation."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import Mock, patch

from adapters.fast64 import import_display_list
from extractor.library import discover
from extractor.targets import targets
from probe_worker import inspect_glb
from test_viewer import synthetic_glb
from viewer_backend import completed_build, REQUIRED_STAGES


class StaticTest(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.repo = Path(temp.name)
        for package, symbol in [
            ("object_plaque", "Plaque"),
            ("object_gi_key", "gGiSmallKeyDL"),
            ("object_gi_shield_1", "gGiDekuShieldDL"),
            ("object_gi_sword_1", "gGiKokiriSwordDL"),
            ("object_ice_objects", "object_ice_objects_DL_000190"),
        ]:
            base = self.repo if package == "object_plaque" else self.repo / "extracted/ntsc-1.0"
            folder = base / "assets/objects" / package
            folder.mkdir(parents=True)
            (folder/"body.c").write_text(f"Gfx {symbol}[] = {{}}; Gfx Helper[] = {{}};")
            (folder/"body.h").write_text(f"extern Gfx {symbol}[];")
        self.index = discover(self.repo)
        self.jobs = targets(self.index)
        self.job = self.jobs["object_plaque/Plaque"]

    def test_only_complete_known_roots(self):
        self.assertEqual(len(self.jobs), 5)
        self.assertEqual(self.job["source"], "assets/objects/object_plaque")
        for job in self.jobs.values():
            self.assertFalse(job["clips"])
            self.assertNotIn("skeleton", job)
            self.assertEqual(job["scale"], .2 if job["package"].startswith("object_gi_") else .1)
        (self.repo/self.job["source"]/"body.c").unlink()
        self.assertNotIn(self.job["id"], targets(discover(self.repo)))

    def test_fast64_display_list(self):
        dl = Mock()
        dl.getImportData.return_value = "{\n#include"
        dl.ootGetIncludedAssetData.return_value = "materials"
        dl.getOOTScale.side_effect = lambda factor: 10 * factor
        oot = Mock()
        oot.get_extracted_path.return_value = "extracted/ntsc-1.0"
        bpy = Mock()
        bpy.context.scene.fast64.oot = oot
        with patch("adapters.fast64.importlib.import_module", return_value=dl):
            for job in self.jobs.values():
                info = import_display_list(bpy, self.repo, "fast64", job)
                self.assertEqual(info["import_factor"], 1/job["scale"])
                args = dl.importMeshC.call_args.args
                self.assertEqual(args[:3], ("materials{\n#include", job["display_list"], 10/job["scale"]))
                self.assertTrue(args[-1].ignore_tlut)
                self.assertEqual(dl.getImportData.call_args.args[0],
                                 [str(self.repo/job["source"]/f) for f in ("body.c", "body.h")])

    def test_static_glb_validation(self):
        path = self.repo/"asset.glb"
        stages = {name: {"status": "pass", "result": None} for name in REQUIRED_STAGES}
        stages["profile_import"]["result"] = dict(armatures=0, bones=0, triangles=4, meshes=1)
        stages["preview_materials"]["result"] = {}
        report = dict(stages=stages, target=self.job, asset_import="preview exported; fidelity unverified",
                      export_mode="preview-materials")
        def verify():
            return completed_build(self.repo, 0, report, dict(raw_returncode=0, exit_code=0, timed_out=False),
                                   self.job)
        synthetic_glb(path, textured=True)
        stages["asset_glb"]["result"] = inspect_glb(path)
        self.assertIsNone(verify()["animation"])
        self.assertIsNone(verify()["warning"])
        stages["profile_import"]["result"]["triangles"] = 5
        with self.assertRaises(RuntimeError):
            verify()
        stages["profile_import"]["result"]["triangles"] = 4
        synthetic_glb(path, textured=True, rigged=True)
        stages["asset_glb"]["result"] = inspect_glb(path)
        with self.assertRaisesRegex(RuntimeError, "Unexpected rig"):
            verify()
