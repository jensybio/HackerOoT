import unittest
from types import SimpleNamespace as NS
from extractor.characters import presets
from adapters.fast64 import character_import


class CharacterTest(unittest.TestCase):
    def test_colors_and_eyes(self):
        source = """
        static void* eyes[] = { gEyeOpenTex, gEyeHalfTex, NULL };
        static Head sHeadInfo[] = { /* ENHY_HEAD_TEST */ { OBJECT_TEST, gHeadDL, eyes }, };
        static Body sSkeletonInfo[] = { /* ENHY_SKEL_TEST */ { OBJECT_BODY, &gBodySkel }, };
        static Info sModelInfo[] = {
            /* ENHY_TYPE_TEST */ { ENHY_HEAD_TEST, ENHY_SKEL_TEST, { 1, 2, 3, 0 },
                                    ENHY_SKEL_TEST, { 255, 18, 0, 255 }, IDLE }, };
        """
        row, = presets(source, "Hy")
        self.assertEqual(row["colors"], ["#010203", "#ff1200"])
        self.assertEqual(row["body"], "object_body")
        self.assertEqual(row["head"]["eyes"], ["gEyeOpenTex", "gEyeHalfTex"])

    def test_actor_override_is_scoped(self):
        class Context:
            def processDLName(self, name):
                return None
        importer = NS(ootGetLimbs=lambda: NS(limb_list=list(range(16))),
                      ootGetLimb=lambda *args: NS(dl_name="original"), OOTF3DContext=Context,
                      getImportData=list, ootGetObjectPath=lambda *args: "head.c",
                      ootGetObjectHeaderPath=lambda *args: "head.h")
        with character_import(importer, {"head": {"package": "head", "dl": "new"}}, "body"):
            self.assertEqual(importer.getImportData(["body.c"]), ["body.c", "head.c", "head.h"])
            importer.ootGetLimbs()
            self.assertEqual(importer.ootGetLimb("", 14, False).dl_name, "new")
            self.assertEqual(importer.ootGetLimb("", 13, False).dl_name, "original")
            ctx = Context()
            layer = NS()
            ctx.materialContext = NS(ootMaterial=NS(opaque=layer, transparent=NS()))
            ctx.processDLName("0x08000000")
            ctx.processDLName("0x09000000")
            self.assertTrue(layer.segment9)
            self.assertFalse(layer.segment8)
        self.assertEqual(importer.ootGetLimb("", 14, False).dl_name, "original")
