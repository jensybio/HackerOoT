import json
from pathlib import Path
import tempfile
import unittest
import struct
from types import SimpleNamespace
from unittest.mock import patch, Mock

import lab
from extractor.source import asset_inventory
from adapters.fast64 import import_reference_preview, import_with_profile, reference_profile, configure_oot
from probe_worker import inspect_glb, export_glb, record, asset_objects


class FoundationTests(unittest.TestCase):
    def test_reference_eye_uses_verified_initial_texture_in_memory(self):
        original = ("u64 openEye[] = {0};\n"
                    "gsDPSetTextureImage(G_IM_FMT_CI, G_IM_SIZ_8b, 1, 0x08000000),")
        parser = SimpleNamespace(getImportData=Mock(return_value=original))
        original_reader = parser.getImportData
        with tempfile.TemporaryDirectory() as directory:
            repo = Path(directory)
            actor = repo / "src/overlays/actors/ovl_En_Zoraban_Girl/z_en_zoraban_girl.c"
            actor.parent.mkdir(parents=True)
            actor.write_text(
                "static void* sEyeTextures[] = { openEye, halfEye };\n"
                "this->eyeIndex = 0;\n"
                "gSPSegment(POLY_OPA_DISP++, 0x08, SEGMENTED_TO_VIRTUAL(sEyeTextures[this->eyeIndex]));"
            )
            def import_asset(_bpy, _profile):
                self.assertIn("1, openEye)", parser.getImportData([]))
            with patch("adapters.fast64.import_with_profile", side_effect=import_asset), \
                 patch("adapters.fast64.importlib.import_module", return_value=parser):
                self.assertEqual(import_reference_preview(None, repo, "fast64"), "openEye")
            self.assertIs(parser.getImportData, original_reader)
            self.assertEqual(parser.getImportData([]), original)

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
                "nodes": [{"name": "Mesh", "mesh": 0, **({"skin": 0} if skin else {})}]}
        if skin:
            data["nodes"].extend([{"name": "root"}, {"name": "tip"}])
            data["skins"] = [{"joints": [1, 2]}]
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

    def test_geometry_export_skips_materials_and_helpers(self):
        class Obj:
            def __init__(self, name, kind, selected=False):
                self.name = name
                self.type = kind
                self.selected = selected
                self.data = SimpleNamespace(materials=Mock())
            def select_set(self, value):
                self.selected = value
            def select_get(self):
                return self.selected

        class LayerObjects(list):
            active = None

        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "test.glb"
            mesh = Obj("Mesh", "MESH")
            rig = Obj("Rig", "ARMATURE")
            helper = Obj("fast64_f3d_material_library_Plane", "MESH", True)
            # Model delayed background view-layer evaluation: newly linked
            # objects only become visible to selection after update().
            objects = LayerObjects([helper])
            def update():
                if mesh not in objects:
                    objects[:] = [mesh, rig, helper]
            layer = SimpleNamespace(objects=objects, update=Mock(side_effect=update))
            def gltf(**kwargs):
                self.assertGreaterEqual(layer.update.call_count, 2)
                self.assertEqual(kwargs["export_materials"], "NONE")
                self.assertTrue(kwargs["export_skins"])
                self.assertTrue(kwargs["use_selection"])
                self.assertFalse(kwargs["export_animations"])
                self.assertFalse(kwargs["export_def_bones"])
                self.assertEqual([o.name for o in objects if o.selected], ["Mesh", "Rig"])
                mesh.data.materials.clear.assert_called_once()
                helper.data.materials.clear.assert_not_called()
                self.write_glb(Path(kwargs["filepath"]))
                return {"FINISHED"}
            bpy = SimpleNamespace(context=SimpleNamespace(view_layer=layer),
                ops=SimpleNamespace(export_scene=SimpleNamespace(gltf=gltf)))
            expected = {"triangles": 1, "armatures": 1, "bone_names_per_armature": {"Rig": ["root", "tip"]}}
            result = export_glb(bpy, path, [mesh, rig], expected)
            self.assertEqual(result["skins"], 1)
            self.assertEqual(result["joint_names_per_skin"], [["root", "tip"]])
            self.assertTrue(path.exists())
            self.assertFalse(path.with_name("test.partial.glb").exists())
            mesh.data.materials.clear.reset_mock()
            expected["bone_names_per_armature"]["Rig"].append("missing")
            with self.assertRaisesRegex(ValueError, "Not all bones"):
                export_glb(bpy, path, [mesh, rig], expected)
            self.assertFalse(path.exists())

    def test_asset_scope_excludes_unrelated_objects(self):
        rig = SimpleNamespace(name="Rig", type="ARMATURE")
        old = SimpleNamespace(name="Existing", type="MESH")
        mesh = SimpleNamespace(name="Mesh", type="MESH", parent=rig, modifiers=[])
        bound = SimpleNamespace(name="Bound", type="MESH", parent=None,
                                modifiers=[SimpleNamespace(type="ARMATURE", object=rig)])
        other = SimpleNamespace(name="Unrelated", type="MESH", parent=None, modifiers=[])
        helper = SimpleNamespace(name="fast64_f3d_material_library_Plane", type="MESH", parent=None, modifiers=[])
        bpy = SimpleNamespace(context=SimpleNamespace(scene=SimpleNamespace(
            objects=[rig, old, mesh, bound, other, helper])))
        self.assertEqual([o.name for o in asset_objects(bpy, {"Existing"})], ["Rig", "Mesh", "Bound"])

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
