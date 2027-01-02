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

from adapters.fast64 import configure_oot, check_clip, import_clips, import_skeleton
from adapters.fast64 import validated_clip, observe_scale, scale_metrics, reference_profile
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

    def test_same_package_candidates(self):
        jobs = targets(self.index)
        self.assertEqual(jobs[self.key]["clips"][0]["symbol"], "Flap")
        for key in ["object_other/A", "object_other/B"]:
            self.assertEqual([c["symbol"] for c in jobs[key]["clips"]], ["Run"])
        self.assertIsNot(self.pool.get("object_other/A"), self.pool.get("object_other/B"))
        with self.assertRaises(KeyError):
            self.pool.get("../../unexpected")

    def test_external_banks(self):
        base = self.folder.parent
        model = base/"object_zl2"
        model.mkdir()
        (model/"body.c").write_text("FlexSkeletonHeader gZelda2Skel = {};")
        key = "object_zl2/gZelda2Skel"
        actor = self.root/"src/overlays/actors/ovl_En_Zl3/z_en_zl3.c"
        actor.parent.mkdir(parents=True)
        actor.write_text("""
            static AnimationHeader* sHobZeldaAnimations[] = {
                &Walk, /* &Ignored, */ &Absent, &gZelda2Anime2Anim_009FBC,
            };
            static AnimationHeader* sHobZeldaAnimations1[] = { &Dance, };
        """)
        files = []
        for bank,names in [(2,["Walk","gZelda2Anime2Anim_009FBC"]), (1,["Dance"])]:
            folder = base/f"object_zl2_anime{bank}"
            folder.mkdir()
            files.append(folder/"animations.c")
            files[-1].write_text("".join(f"AnimationHeader {n} = {{}};\n" for n in names))
        self.pool.register(discover(self.root))
        job = self.pool.jobs[key]
        self.assertIn("Absent", job["bank_warnings"][0])
        self.assertEqual([c["bank"]["library_index"] for c in job["clips"]], [3,1,4])
        self.assertEqual(job["clips"][0]["bank"]["label"], "Idle")
        self.assertEqual(job["clips"][2]["bank"]["package_index"], 1)
        self.assertEqual(job["clips"][2]["path"], files[1].relative_to(self.root).as_posix())
        cache = self.pool.get(key)
        other = self.pool.get(self.key)
        unchanged = other.key()
        for source in [*files,actor]:
            old = cache.key()
            source.write_text(source.read_text()+"\n")
            self.assertNotEqual(cache.key(), old)
            self.assertEqual(other.key(), unchanged)
        files[0].unlink()
        self.pool.register(discover(self.root))
        clips = self.pool.jobs[key]["clips"]
        self.assertEqual([c["bank"]["library_index"] for c in clips], [4])
        actor.unlink()
        self.pool.register(discover(self.root))
        job = self.pool.jobs[key]
        self.assertNotIn("library_index",job["clips"][0]["bank"])
        self.assertIn("numbering disabled",job["bank_warnings"][0])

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
            self.assertEqual(args.actorScale, 100)
            self.assertFalse(args.autoDetectActorScale)
            (self.root/"src/overlays/actors/ovl_En_Firefly").mkdir(parents=True)
            import_skeleton(bpy, self.root, "fast64", job)
            args = module.return_value.ootImportSkeletonC.call_args.args[1]
            self.assertTrue(args.autoDetectActorScale)
            self.assertEqual(args.actorScale, 100)
            profile = reference_profile(self.root)["scene_settings"]
            self.assertEqual(profile["fast64.oot.skeletonImportSettings.actorScale"], 100)

    def test_scale_source_and_effective_rig_factor(self):
        for name, factor in (("Boss_Goma", None), ("En_Firefly", 200), ("En_Rd", 100),
                             ("En_Zoraban_Girl", 100), (None, None)):
            overlay = "ovl_" + name if name else None
            lookup = Mock(return_value=factor)
            importer = SimpleNamespace(ootReadActorScale=lookup)
            with patch("adapters.fast64.importlib.import_module", return_value=importer):
                with observe_scale("fast64", overlay) as info:
                    if overlay:
                        self.assertEqual(importer.ootReadActorScale(".", overlay, False), factor)
                self.assertIs(importer.ootReadActorScale, lookup)
            rig = SimpleNamespace(type="ARMATURE", ootActorScale=factor or 100)
            result = scale_metrics([rig], info)
            self.assertEqual(result["overlay"], overlay)
            self.assertEqual(result["actor_scale"], .005 if name == "En_Firefly" else .01)
            self.assertEqual(result["import_factor"], factor or 100)
            self.assertIn("Fast64" if factor else "Engine default", result["source"])
        for bad in (0, 10, float("nan")):
            rig.ootActorScale = bad
            with self.assertRaises(ValueError):
                scale_metrics([rig], info)

    def test_clip_limits_and_fallback(self):
        data = ([0,1,2], [[0,0,0],[1,1,1]], 1, 2)
        self.assertEqual(check_clip(data, 1), 2)
        with self.assertRaises(ValueError):
            check_clip(data, 2)
        with self.assertRaises(ValueError):
            check_clip((*data[:3], 3), 1)
        rig = Mock(type="ARMATURE")
        rig.data.bones = [1]
        rig.animation_data.nla_tracks = []
        bpy = Mock()
        def add_action(obj, path, symbol, *args):
            action = SimpleNamespace(frame_range=(0, 3 if symbol == "Broken" else 1))
            obj.animation_data.action = action
            strip = SimpleNamespace(action=action, action_slot=True)
            obj.animation_data.nla_tracks.insert(0, SimpleNamespace(strips=[strip]))
        with patch("adapters.fast64.importlib.import_module") as module:
            importer = module.return_value
            importer.ootGetAnimationData.return_value = data
            importer.ootImportNonLinkAnimationC.side_effect = add_action
            job = self.pool.jobs[self.key]
            job["clips"] = [dict(job["clips"][0], symbol=s) for s in ("Flap","Broken","Rest")]
            args = bpy,self.root,"fast64",[rig],job
            result = import_clips(*args)
            self.assertEqual([c["symbol"] for c in result["clips"]], ["Flap","Rest"])
            self.assertIn("Broken", result["warning"])
            self.assertEqual(len(rig.animation_data.nla_tracks), 2)
            self.assertIsNone(rig.animation_data.action)
            rig.data.bones.append(2)
            result = import_clips(*args)
            self.assertIn("Incompatible", result["warning"])
            self.assertEqual(importer.ootImportNonLinkAnimationC.call_count, 3)
            rig.animation_data_clear.assert_called_once()

    def test_impa_reader_uses_only_engine_channels_and_restores_parser(self):
        job = dict(package="object_im", skeleton="gImpaSkel")
        parser = Mock()
        importer = SimpleNamespace(ootGetAnimationData=parser)
        joints = [(n, 0, 0) for n in range(19)]
        for name, count in (("gImpaStartWhistlingAnim", 40), ("gImpaWhistlingAnim", 55)):
            data = list(range(19)), joints, 19, count
            with validated_clip(importer, job, name, 16, data) as frames:
                self.assertEqual(frames, count)
                self.assertEqual(importer.ootGetAnimationData()[1], joints[:17])
            self.assertIs(importer.ootGetAnimationData, parser)
            self.assertEqual(len(joints), 19)
            for profile, symbol, size, table in (
                    (job, "Other", 16, data), (job, name, 17, data),
                    (dict(job, package="other"), name, 16, data),
                    (dict(job, skeleton="other"), name, 16, data),
                    (job, name, 16, (*data[:3], count + 1)),
                    (job, name, 16, (data[0], joints[:-1], 19, count)),
                    (job, name, 16, (data[0], [(999, 0, 0)] + joints[1:], 19, count))):
                with self.assertRaises(ValueError), validated_clip(importer, profile, symbol, size, table):
                    self.fail("Invalid clip accepted")
            with self.assertRaises(RuntimeError), validated_clip(importer, job, name, 16, data):
                raise RuntimeError("Import failed")
            self.assertIs(importer.ootGetAnimationData, parser)

    def test_actor_default_then_idle(self):
        self.file.write_text(self.file.read_text()+" AnimationHeader Idle = {}; AnimationHeader Attack = {};")
        overlay = self.root/"src/overlays/actors/ovl_En_Firefly"
        overlay.mkdir(parents=True)
        actor = overlay/"z_en_firefly.c"
        actor.write_text("// SkelAnime_Init(p, r, &Fly, &Attack, 0);\nSkelAnime_InitFlex(p, r, &Fly, &Flap, 0);")
        index = discover(self.root)
        def names():
            return [c["symbol"] for c in targets(index,self.root)[self.key]["clips"]]
        self.assertEqual(names(), ["Flap","Idle","Attack"])
        actor.write_text("")
        self.assertEqual(names()[0], "Idle")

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
            job["clips"] = [{"symbol": "Rest"}, {"symbol": "Jump"}]
            imported = [dict(symbol=s, name=s, frames=n) for s,n in (("Rest",3),("Jump",8))]
            stages["idle_animation"]["result"] = dict(clips=imported, fps=30, warning="Skipped broken")
            actual.update(animations=2, clips=[dict(name=c["name"], samples=c["frames"], start=0,
                                                  end=(c["frames"]-1)/30) for c in reversed(imported)])
            result = completed_build(self.root,0,report,exit_info,job)
            self.assertIn("Skipped broken", result["warning"])
            job["banks"] = ["external"]
            job["clips"].insert(1, dict(symbol="Broken"))
            job["clips"][-1]["bank"] = dict(package="external",library_index=3)
            result = completed_build(self.root,0,report,exit_info,job)
            self.assertEqual(result["animation"]["clips"][1]["bank"]["library_index"], 3)
            actual["clips"][0]["samples"] = 3
            with self.assertRaisesRegex(RuntimeError, "timing mismatch"):
                completed_build(self.root,0,report,exit_info,job)
            actual["clips"][0]["samples"] = 8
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
