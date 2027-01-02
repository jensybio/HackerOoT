"""Small checkout fixtures for the discovery API. No ROM or Blender."""
import json
from pathlib import Path
import tempfile
import threading
import unittest
from unittest.mock import patch
from urllib.request import urlopen

from extractor.library import discover
from launch import Server


class LibraryTest(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.write("include/tables/object_table.h", """
/* 0x0000 */ DEFINE_OBJECT_UNSET(OBJECT_INVALID)
/* 0x0001 */ DEFINE_OBJECT_EMPTY(object_old, OBJECT_OLD)
/* 0x0002 */ DEFINE_OBJECT(object_cow, OBJECT_COW)
/* 0x0060 */ DEFINE_OBJECT(object_zl2, OBJECT_ZL2)
/* 0x014E */ DEFINE_OBJECT(object_zl2_anime1, OBJECT_ZL2_ANIME1)
/* 0x014F */ DEFINE_OBJECT(object_zl2_anime2, OBJECT_ZL2_ANIME2)
""")
        self.write("assets/xml/objects/object_zl2.xml",
                   '<Root><File><Skeleton Name="gZelda2Skel" Type="Flex"/></File></Root>')
        self.write("assets/xml/objects/object_zl2_anime1.xml",
                   '<Root><Animation Name="Anim"/></Root>')
        self.write("assets/xml/objects/object_cow.xml",
                   '<Root><Skeleton Name="gCowBodySkel"/><Skeleton Name="gCowTailSkel"/></Root>')

    def write(self, name, data):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(data)

    def test_npc_bodies_and_mixed_packages(self):
        for package, symbols in {
                "km1": ["gKm1Skel"], "sa": ["gSariaSkel"], "rl": ["object_rl_Skel_007B38"],
                "fish": ["gFishingOwnerSkel", "gFishingFishSkel", "gFishingLoachSkel"],
                "mu": ["gDancingCoupleSkel", "object_mu_Skel_004F70"]}.items():
            self.write(f"assets/objects/object_{package}/model.c",
                       "".join(f"SkeletonHeader {sym} = {{}};\n" for sym in symbols))
        models = {m["symbol"]: m for m in discover(self.root)["models"]}
        self.assertEqual(models["gKm1Skel"]["name"], "Kokiri Boy")
        self.assertEqual(models["gKm1Skel"]["alias"], "Km1")
        self.assertEqual(models["object_rl_Skel_007B38"]["name"], "Rauru")
        self.assertEqual(models["gFishingOwnerSkel"]["key"], "object_fish/gFishingOwnerSkel")
        self.assertEqual(models["gDancingCoupleSkel"]["name"], "Dancing Couple")
        self.assertEqual(models["object_mu_Skel_004F70"]["name"], "Haggling Townspeople")
        for symbol in ("gFishingOwnerSkel", "gSariaSkel", "gKm1Skel", "object_mu_Skel_004F70"):
            self.assertEqual(models[symbol]["category"], "NPCs")
        for symbol in ("gFishingFishSkel", "gFishingLoachSkel"):
            self.assertNotEqual(models[symbol]["category"], "NPCs")

    def test_metadata_only(self):
        data = discover(self.root)
        self.assertEqual(data["summary"]["registered"], 4)
        self.assertEqual(data["summary"]["with_c"], 0)
        self.assertTrue(data["warnings"])
        self.assertEqual([m["name"] for m in data["models"]], ["Adult Zelda", "Cow Body", "Cow Tail"])
        self.assertEqual(data["models"][0]["related"], ["object_zl2", "object_zl2_anime1", "object_zl2_anime2"])
        self.assertEqual(data["objects"][1]["id"], "0x0060")

    def test_sources_and_provenance(self):
        self.write("assets/objects/object_cow/model.h", "extern FlexSkeletonHeader gCowBodySkel;")
        self.write("extracted/ntsc-1.0/assets/objects/object_cow/model.c",
                   "FlexSkeletonHeader gCowBodySkel = {}; /* SkeletonHeader Bad = {}; */")
        self.write("extracted/ntsc-1.0/assets/objects/object_cow/eye.png", "")
        self.write("extracted/ntsc-1.0/assets/objects/object_cow/eye.inc.c", "Gfx fragment[] = {};")
        self.write("extracted/other/assets/objects/object_cow/alt.c", "SkeletonHeader Wrong = {};")
        data = discover(self.root)
        cow = data["objects"][0]
        self.assertEqual(cow["counts"], {"Skeletons": 2})
        self.assertEqual(len(cow["images"]), 1)
        self.assertTrue(cow["resources"][0]["defined"])
        self.assertEqual(len(cow["resources"][0]["files"]), 3)
        self.assertEqual(data["warnings"], [])

    def test_display_list_roots_and_bad_xml(self):
        self.write("assets/objects/object_plaque/mesh.c",
                   "Gfx part[] = {}; Gfx Plaque[] = {gsSPDisplayList(part)};")
        self.write("assets/xml/objects/object_zl2_anime2.xml", "<Root>")
        data = discover(self.root)
        self.assertEqual(data["summary"]["issues"], 1)
        self.assertEqual(data["summary"]["packages"], 5)
        self.assertEqual([m["symbol"] for m in data["models"] if m["kind"] == "Display list"], ["Plaque"])
        self.assertEqual(data["objects"][1]["counts"]["Display lists"], 2)

    def test_outside_symlink(self):
        with tempfile.TemporaryDirectory() as external:
            path = self.root / "assets/objects/object_cow"
            path.mkdir(parents=True)
            file = Path(external) / "secret.c"
            file.write_text("Gfx Outside[] = {};")
            (path / "secret.c").symlink_to(file)
            data = discover(self.root)
            self.assertNotIn("Outside", json.dumps(data))
            self.assertTrue(data["objects"][0]["issues"])

    def test_http_rescan(self):
        with patch("launch.REPO", self.root), Server(("127.0.0.1", 0), self.root, None) as server:
            thread = threading.Thread(target=server.serve_forever, daemon=True)
            thread.start()
            base = f"http://127.0.0.1:{server.server_port}"
            try:
                self.assertIn(b"createLibrary", urlopen(base+"/library.js").read())
                self.assertEqual(json.load(urlopen(base+"/api/library"))["summary"]["with_c"], 0)
                self.write("assets/objects/object_cow/cow.c", "Gfx body[] = {};")
                self.assertEqual(json.load(urlopen(base+"/api/library"))["summary"]["with_c"], 1)
            finally:
                server.shutdown()
                thread.join()
