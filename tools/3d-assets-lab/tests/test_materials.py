"""Asset-free checks for the pinned Fast64 RGB field layout."""
import json
from types import SimpleNamespace
import unittest

from adapters.preview_materials import material_settings


def cycle(a, b, c, d):
    return SimpleNamespace(A=a, B=b, C=c, D=d)


class MaterialTest(unittest.TestCase):
    def setUp(self):
        self.rdp = SimpleNamespace(g_lighting=True, g_tex_gen=True, g_tex_gen_linear=True)
        self.mat = SimpleNamespace(
            rdp_settings=self.rdp, set_prim=True, set_env=True,
            prim_color=(1, 1, 1, 1), env_color=(.05, .08, .1, 1), prim_lod_frac=128/255,
            combiner1=cycle("TEXEL0", "PRIMITIVE", "PRIM_LOD_FRAC", "TEXEL0"),
            combiner2=cycle("PRIMITIVE", "ENVIRONMENT", "COMBINED", "ENVIRONMENT"))

    def test_linear_highlight(self):
        info = json.loads(json.dumps(material_settings(self.mat, 0, "I8")))
        self.assertEqual(info["mapping"], "linear")
        self.assertEqual(info["combine"], "gloss")
        self.assertAlmostEqual(info["lod"], 128/255)
        self.assertEqual(info["environment"], [.05, .08, .1])
        self.assertEqual(info["cycles"][1][-1], "ENVIRONMENT")

    def test_ramp_independent_of_mapping(self):
        self.mat.combiner1 = cycle("PRIMITIVE", "ENVIRONMENT", "TEXEL0", "ENVIRONMENT")
        self.mat.combiner2 = cycle("COMBINED", "0", "SHADE", "0")
        self.rdp.g_tex_gen_linear = False
        self.assertEqual(material_settings(self.mat, 0, "I8")["mapping"], "sphere")
        self.rdp.g_tex_gen = False
        info = material_settings(self.mat, 0, "I8")
        self.assertNotIn("mapping", info)
        self.assertEqual(info["combine"], "ramp")

    def test_fallbacks(self):
        self.assertNotIn("combine", material_settings(self.mat, 1, "I8"))
        self.assertNotIn("combine", material_settings(self.mat, 0, "RGBA16"))
        self.mat.combiner2.D = "TEXEL1"
        self.assertEqual(material_settings(self.mat, 0, "I8"), {"mapping": "linear"})
        self.rdp.g_lighting = False
        self.assertEqual(material_settings(self.mat, 0, "I8"), {})
