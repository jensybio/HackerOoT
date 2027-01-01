"""Static import contracts without a ROM or Blender installation."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import Mock, patch

from adapters.fast64 import import_display_list
from extractor.library import discover
from extractor.targets import targets
from extractor.shared_textures import texture_data
from viewer_backend import fingerprint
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

    def test_shared_item_textures_and_cache(self):
        base = self.repo / "extracted/ntsc-1.0/assets/objects"
        keep = base / "gameplay_keep"
        keep.mkdir()
        header = keep / "gameplay_keep.h"
        header.write_text("#define gEffUnknown10Tex_WIDTH 32\n#define gEffUnknown10Tex_HEIGHT (32)\n")
        xml = self.repo / "assets/xml/objects/gameplay_keep.xml"
        xml.parent.mkdir(parents=True)
        xml.write_text('<Root><Texture Name="gEffUnknown9Tex" Format="i8" Width="32" Height="32"/></Root>')
        arrays = []
        for n in (9, 10):
            name = f"gEffUnknown{n}Tex"
            (keep/f"{name}.i8.png").write_bytes(b"fixture")
            arrays.append(f'u64 {name}[] = {{\n#include "assets/objects/gameplay_keep/{name}.i8.inc.c"\n}};')
        source = keep / "gameplay_keep.c"
        source.write_text("\n".join(arrays))
        for job in self.jobs.values():
            if job["package"].startswith("object_gi_"):
                name = "gEffUnknown9Tex" if job["package"] == "object_gi_key" else "gEffUnknown10Tex"
                (self.repo/job["source"]/"body.c").write_text(
                    f'Gfx {job["display_list"]}[] = {{ gsDPLoadTextureBlock({name}, G_IM_FMT_I, '
                    f'G_IM_SIZ_8b, {name}_WIDTH, {name}_HEIGHT, 0, 0, 0, 0, 0, 0, 0) }};')
        index = discover(self.repo)
        jobs = targets(index, self.repo)
        def keys():
            return {k: fingerprint(self.repo, job=v) for k,v in jobs.items()}
        for key, job in jobs.items():
            if not job["package"].startswith("object_gi_"):
                self.assertNotIn("shared_textures", job)
                continue
            model = next(m for m in index["models"] if m["key"] == key)
            self.assertIn("gameplay_keep", model["related"])
            name = "gEffUnknown9Tex" if job["package"] == "object_gi_key" else "gEffUnknown10Tex"
            local = (self.repo/job["source"]/"body.c").read_text()
            data = texture_data(self.repo, job, local)
            self.assertIn(f"#define {name}_WIDTH 32", data)
            self.assertIn(f"#define {name}_HEIGHT 32", data)
            self.assertIn(f"{name}.i8.inc.c", data)
            self.assertEqual(data.count("#include"), 1)
            self.assertEqual(texture_data(self.repo, job, data), data)
        before = keys()
        (keep/"gEffUnknown10Tex.i8.png").write_bytes(b"changed")
        after = keys()
        self.assertEqual({k for k in before if before[k] != after[k]},
                         {"object_gi_shield_1/gGiDekuShieldDL", "object_gi_sword_1/gGiKokiriSwordDL"})
        for file in (header, source, xml):
            before = keys()
            file.write_text(file.read_text()+"\n")
            self.assertNotEqual(before, keys())

    def test_included_commands_and_xml_owner(self):
        key = "object_gi_key/gGiSmallKeyDL"
        folder = self.repo/self.jobs[key]["source"]
        xml = self.repo/"assets/xml/objects/object_gi_key.xml"
        xml.parent.mkdir(parents=True)
        xml.write_text('<Root><ExternalFile OutPath="assets/objects/gameplay_keep"/></Root>')
        local = 'Gfx gGiSmallKeyDL[] = {\n#include "assets/objects/object_gi_key/gGiSmallKeyDL.inc.c"\n};'
        (folder/"body.c").write_text(local)
        commands = folder/"gGiSmallKeyDL.inc.c"
        commands.write_text("gsDPLoadTextureBlock(gEffUnknown9Tex, G_IM_FMT_I, G_IM_SIZ_8b, "
                            "gEffUnknown9Tex_WIDTH, gEffUnknown9Tex_HEIGHT, 0, 0, 0, 0, 0, 0, 0)")
        for owner in ("gameplay_keep", "unrelated"):
            root = folder.parent/owner
            root.mkdir()
            (root/"shared.c").write_text(f'u64 gEffUnknown9Tex[] = {{\n#include "assets/objects/{owner}/gEffUnknown9Tex.i8.inc.c"\n}};')
        (xml.parent/"gameplay_keep.xml").write_text(
            '<Root><Texture Name="gEffUnknown9Tex" Format="i8" Width="32" Height="32"/></Root>')
        job = targets(discover(self.repo), self.repo)[key]
        data = texture_data(self.repo, job, local)
        self.assertIn("#define gEffUnknown9Tex_WIDTH 32", data)
        self.assertIn("#define gEffUnknown9Tex_HEIGHT 32", data)
        self.assertIn("gameplay_keep/gEffUnknown9Tex.i8.inc.c", data)
        self.assertNotIn("unrelated", data)
        before = fingerprint(self.repo, job=job)
        xml.write_text(xml.read_text()+"\n")
        self.assertNotEqual(before, fingerprint(self.repo, job=job))
        before = fingerprint(self.repo, job=job)
        commands.write_text(commands.read_text()+"\n")
        self.assertNotEqual(before, fingerprint(self.repo, job=job))

    def test_missing_external_dimensions_reported_before_import(self):
        key = "object_gi_key/gGiSmallKeyDL"
        folder = self.repo/self.jobs[key]["source"]
        xml = self.repo/"assets/xml/objects/object_gi_key.xml"
        xml.parent.mkdir(parents=True)
        xml.write_text('<Root><ExternalFile OutPath="assets/objects/gameplay_keep"/></Root>')
        local = 'Gfx gGiSmallKeyDL[] = {\n#include "key.inc.c"\n};'
        (folder/"body.c").write_text(local)
        (folder/"key.inc.c").write_text('#include "nested.inc.c"')
        (folder/"nested.inc.c").write_text(
            '#include "key.inc.c"\ngsDPLoadTextureBlock(gEffUnknown9Tex, G_IM_FMT_I, G_IM_SIZ_8b, '
            'gEffUnknown9Tex_WIDTH, gEffUnknown9Tex_HEIGHT, 0),')
        job = targets(discover(self.repo), self.repo)[key]
        self.assertEqual(len(job["display_includes"]), 2)
        with self.assertRaisesRegex(ValueError, "gGiSmallKeyDL.*gEffUnknown9Tex_WIDTH.*gameplay_keep"):
            texture_data(self.repo, job, local)

    def test_local_and_ambiguous_names(self):
        plaque = self.repo/self.job["source"]/"body.c"
        plaque.write_text("Gfx Plaque[] = { SharedTex, LocalTex, /* UnusedTex */ }; u64 LocalTex[] = {};")
        for package in ("object_a", "object_b"):
            folder = plaque.parent.parent/package
            folder.mkdir()
            (folder/"body.c").write_text("u64 SharedTex[] = {};")
        (folder/"more.c").write_text("u64 LocalTex[] = {}; u64 UnusedTex[] = {};")
        jobs = targets(discover(self.repo), self.repo)
        self.assertNotIn("shared_textures", jobs[self.job["id"]])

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
