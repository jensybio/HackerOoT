"""Model selection, cache isolation and optional clip checks with no Blender install."""
import json
from pathlib import Path
import tempfile
import threading
from types import SimpleNamespace
import unittest
from unittest.mock import patch, Mock
from urllib.request import urlopen, Request
from urllib.error import HTTPError

from adapters.fast64 import configure_oot, check_clip, import_single_clip, import_skeleton
from extractor.library import discover
from extractor.targets import targets
from launch import Server
from viewer_backend import BuildCache, ModelCaches, completed_build, REQUIRED_STAGES
from test_viewer import builder


class ModelsTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.folder = self.root / "extracted/ntsc-1.0/assets/objects/object_firefly"
        self.folder.mkdir(parents=True)
        self.file = self.folder / "object_firefly.c"
        self.file.write_text("SkeletonHeader Fly = {}; AnimationHeader Flap = {};")
        other = self.root / "assets/objects/object_other"
        other.mkdir(parents=True)
        (other/"body.c").write_text("FlexSkeletonHeader A = {}; FlexSkeletonHeader B = {}; AnimationHeader Run = {};")
        self.key = "object_firefly/Fly"
        self.ref = BuildCache(self.root/"cache", key=lambda:"ref", builder=builder)
        self.pool = ModelCaches(self.ref, self.root)
        self.index = discover(self.root)
        self.pool.register(self.index)

    def test_select_clip_only_for_unambiguous_pairs(self):
        jobs = targets(self.index)
        self.assertEqual(jobs[self.key]["clip"]["symbol"], "Flap")
        self.assertNotIn("clip", jobs["object_other/A"])
        self.assertNotIn("clip", jobs["object_other/B"])
        self.assertIsNot(self.pool.get("object_other/A"), self.pool.get("object_other/B"))
        with self.assertRaises(KeyError):
            self.pool.get("../../unexpected")

    def test_adapter(self):
        job = self.pool.jobs[self.key]
        settings = SimpleNamespace(actorScale=10, removeDoubles=True, importNormals=True, drawLayer="Opaque")
        oot = SimpleNamespace(skeletonImportSettings=settings)
        scene = SimpleNamespace(fast64=SimpleNamespace(oot=oot), ootDecompPath=str(self.root))
        bpy = SimpleNamespace(context=SimpleNamespace(scene=scene))
        configure_oot(bpy, self.root)
        self.assertEqual(oot.oot_version, "ntsc-1.0")
        with patch("adapters.fast64.importlib.import_module") as module:
            import_skeleton(bpy, self.root, "fast64", job)
            args = module.return_value.ootImportSkeletonC.call_args.args[1]
            self.assertEqual((args.folder,args.name), ("object_firefly","Fly"))
            self.assertIsNone(args.actorOverlayName)
            self.assertFalse(args.import_animations)

    def test_clip_limits_and_fallback(self):
        data = ([0,1,2], [[0,0,0],[1,1,1]], 1, 2)
        self.assertEqual(check_clip(data, 1), 2)
        with self.assertRaises(ValueError):
            check_clip(data, 2)
        with self.assertRaises(ValueError):
            check_clip((*data[:3], 3), 1)
        rig = Mock(type="ARMATURE")
        rig.data.bones = [1]
        rig.animation_data.action.frame_range = (0,1)
        bpy = Mock()
        with patch("adapters.fast64.importlib.import_module") as module:
            importer = module.return_value
            importer.ootGetAnimationData.return_value = data
            args = bpy,self.root,"fast64",[rig],self.pool.jobs[self.key]
            self.assertEqual(import_single_clip(*args)["frames"], 2)
            rig.data.bones.append(2)
            result = import_single_clip(*args)
            self.assertIn("Incompatible", result["warning"])
            importer.ootImportNonLinkAnimationC.assert_called_once()
            rig.animation_data_clear.assert_called_once()

    def test_rig_only_validation(self):
        job = self.pool.jobs["object_other/A"]
        actual = dict(triangles=4, skins=1, skinned_primitives=1, skinned_nodes=1,
                      materials=1, images=0, textured_primitives=0, animations=0,
                      clips=[], joint_names_per_skin=[["Hip","Head"]])
        stages = {s:{"status":"pass","result":None} for s in REQUIRED_STAGES}
        stages["profile_import"]["result"] = dict(triangles=4, bones=2,
                                                  bone_names_per_armature={"Rig":["Hip","Head"]})
        stages["asset_glb"]["result"] = actual
        stages["preview_materials"]["result"] = {}
        report = dict(stages=stages, target=job, asset_import="preview exported; fidelity unverified",
                      export_mode="preview-materials")
        exit_info = dict(exit_code=0, raw_returncode=0, timed_out=False)
        with patch("viewer_backend.inspect_glb",return_value=actual):
            result = completed_build(self.root,0,report,exit_info,job)
            self.assertIsNone(result["animation"])
            self.assertIn("No embedded",result["warning"])
            actual["joint_names_per_skin"] = [["Hip"]]
            with self.assertRaisesRegex(RuntimeError,"joints missing"):
                completed_build(self.root,0,report,exit_info,job)

    def test_cache_isolation_and_reuse(self):
        cache = self.pool.get(self.key)
        cache.builder = builder
        self.pool.request(self.key)
        cache.thread.join(3)
        generation = cache.current["generation"]
        second = ModelCaches(self.ref, self.root)
        second.register(self.index)
        data,code = second.request(self.key)
        self.assertEqual(code,200)
        self.assertEqual(data["current"]["generation"],generation)
        self.file.write_text(self.file.read_text()+"\n")
        self.assertTrue(second.status(self.key)["stale"])
        other = self.pool.get("object_other/A")
        other.builder = Mock(side_effect=RuntimeError("test failure"))
        self.pool.request("object_other/A")
        other.thread.join(3)
        self.assertIn("test failure",other.error)
        self.assertEqual(cache.current["generation"],generation)
        self.assertIsNone(cache.error)

    def test_api(self):
        with patch("launch.REPO",self.root), Server(("127.0.0.1",0),self.root,self.ref) as srv:
            thread = threading.Thread(target=srv.serve_forever,daemon=True)
            thread.start()
            origin = f"http://127.0.0.1:{srv.server_port}"
            def post(key):
                return urlopen(Request(origin+"/api/open?model="+key,method="POST",headers={"Origin":origin}))
            try:
                json.load(urlopen(origin+"/api/library"))
                cache = srv.models.get(self.key)
                cache.builder = builder
                self.assertEqual(post(self.key).status,202)
                cache.thread.join(3)
                data = json.load(post(self.key))
                self.assertEqual(data["asset"]["skeleton"],"Fly")
                url = origin+"/api/model.glb?generation="+data["current"]["generation"]
                self.assertEqual(urlopen(url+"&model="+self.key).read(4),b"glTF")
                with self.assertRaises(HTTPError):
                    urlopen(url+"&model=object_other/A")
                with self.assertRaises(HTTPError):
                    post("not_in_index")
            finally:
                srv.shutdown()
                thread.join()
