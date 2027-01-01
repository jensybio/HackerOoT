import json
from pathlib import Path
import struct
import tempfile
from types import SimpleNamespace as NS
import unittest
from unittest.mock import patch

from adapters import flipbooks
from extractor.targets import OVERLAYS, actor_sources, npc_overlay
from extractor.library import category
from probe_worker import inspect_glb
from test_viewer import synthetic_glb


class Flipbooks(unittest.TestCase):
    def test_npc_profiles(self):
        for suffix, skeleton, lengths in [
                ("ma1", "gMalonChildSkel", [3, 3]), ("ma2", "gMalonAdultSkel", [3, 3]),
                ("ru1", "gRutoChildSkel", [6, 3]), ("ru2", "gAdultRutoSkel", [3, 3]),
                ("im", "gImpaSkel", [3, 3]), ("nb", "gNabooruSkel", [4, 4]),
                ("zo", "gZoraSkel", [3])]:
            package = "object_" + suffix
            self.assertEqual(category(package), "NPCs")
            context = NS(flipbooks={})
            arrays = NS(TextureFlipbook=lambda name, mode, symbols: NS(textureNames=symbols))
            importer = NS(ootReadTextureArrays=None)
            with patch.object(flipbooks.importlib, "import_module", side_effect=[importer, arrays]):
                with flipbooks.observe("fast64") as names:
                    importer.ootReadTextureArrays(".", OVERLAYS[package], skeleton, context, False, None)
            self.assertEqual([len(names[i, "Opaque"]) for i in range(8, 8+len(lengths))], lengths)
            self.assertTrue(names[8, "Opaque"][0].endswith("EyeOpenTex"))
            if suffix in ("ma1", "ma2", "ru1"):
                self.assertTrue(all("Mouth" in name for name in names[9, "Opaque"]))
            elif suffix != "zo":
                self.assertEqual(names[8, "Opaque"], names[9, "Opaque"])
        self.assertEqual(flipbooks.label("gMalonChildSmilingMouthTex"), "Smiling")

    def test_unique_actor_and_skeleton_required(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            actor = root / "src/overlays/actors/ovl_En_Test"
            actor.mkdir(parents=True)
            source = """ActorProfile Example = { ACTOR_TEST, /**/ ACTORCAT_NPC, FLAGS, OBJECT_TEST, };
                SkelAnime_InitFlex(play, anim, &gTestSkel, &gTestIdle, NULL);
                gSPSegment(POLY_OPA_DISP++, 0x08, texture);"""
            (actor / "first.c").write_text(source)
            defaults, owners = actor_sources(root)
            self.assertEqual(defaults["gTestSkel"], {"gTestIdle"})
            package = {"enum": "OBJECT_TEST"}
            self.assertEqual(npc_overlay(owners, package, "gTestSkel"), actor.name)
            self.assertIsNone(npc_overlay(owners, package, "gOtherSkel"))
            (actor / "second.c").write_text(source)
            self.assertIsNone(npc_overlay(actor_sources(root)[1], package, "gTestSkel"))

    def test_child_overlay_and_scoped_reader(self):
        for suffix in ("1", "4"):
            self.assertEqual(OVERLAYS["object_zl" + suffix], "ovl_En_Zl" + suffix)
        with tempfile.TemporaryDirectory() as folder:
            xml = Path(folder) / "assets/xml/objects/object_zl1.xml"
            xml.parent.mkdir(parents=True)
            xml.write_text("""<Root>
                <Texture Name="gChildZelda1EyeWideTex" Format="ci8" Width="32" Height="32" TlutOffset="0x6CD8"/>
                <Texture Name="gChildZelda1MouthNeutralTex" Format="ci8" Width="32" Height="32" TlutOffset="0x6ED0"/>
                <Texture Name="gChildZelda1EyeBadTex" Format="ci8" Width="32" Height="32" TlutOffset="0x6ED0"/>
                </Root>""")
            def read(base, overlay, skeleton, context, link, index):
                context.flipbooks[11, "Transparent"] = NS(textureNames=["A", "B"])
            arrays = NS(TextureFlipbook=lambda name, mode, symbols: NS(textureNames=symbols))
            importer = NS(ootReadTextureArrays=read)
            context = NS(flipbooks={})
            with patch.object(flipbooks.importlib, "import_module", side_effect=[importer, arrays]):
                with flipbooks.observe("fast64") as names:
                    importer.ootReadTextureArrays(folder, "ovl_En_Zl1", "gChildZelda1Skel", context, False, None)
            self.assertIs(importer.ootReadTextureArrays, read)
            self.assertEqual(names[8, "Opaque"], ["gChildZelda1EyeWideTex"])
            self.assertEqual(names[9, "Opaque"], names[8, "Opaque"])
            self.assertEqual(names[10, "Opaque"], ["gChildZelda1MouthNeutralTex"])
            self.assertEqual(names[11, "Transparent"], ["A", "B"])

    def test_frames_and_glb(self):
        symbols = ["gChuGirlEyeOpenTex", "gChuGirlEyeHalfTex", "gChuGirlEyeClosedTex", "gChuGirlEyeHalfTex"]
        library = flipbooks.Library({(8, "Opaque"): symbols})
        images = [NS(image=NS(size=(32,32))) for _ in symbols]
        source = NS(flipbookGroup=NS(flipbook0=NS(enable=True, textures=images)),
                    f3d_mat=NS(draw_layer=NS(oot="Opaque"),
                               tex0=NS(tex_reference="0x08000000",tex=images[0].image)))
        with patch.object(flipbooks, "png", return_value="image") as save:
            for name in ("left", "right"):
                library.collect(source, 0, name)
        self.assertEqual(save.call_count, 2)
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "sample.glb"
            synthetic_glb(path, textured=True)
            before = inspect_glb(path)
            library.embed(path)
            data = path.read_bytes()
            size = struct.unpack_from("<I", data, 12)[0]
            self.assertEqual(size % 4, 0)
            books = json.loads(data[20:20+size])["extras"]["labFlipbooks"]
            self.assertEqual(inspect_glb(path)["triangles"], before["triangles"])
            channel, = books["channels"]
            self.assertEqual(channel["materials"], ["left", "right"])
            self.assertEqual([f["label"] for f in channel["frames"]], ["Open","Half","Closed"])
            self.assertEqual(channel["kind"], "eye")
            self.assertEqual(set(books["images"]), set(symbols[1:]))
        self.assertEqual(flipbooks.label("gZorabanGirlSkel_treasure_cheat_shop_gal_eye_open_up_ci8_ci8"), "Open Up")
