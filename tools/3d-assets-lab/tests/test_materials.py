"""Asset-free checks for the pinned Fast64 RGB and alpha field layout."""
import json
from types import SimpleNamespace
import unittest

from adapters.preview_materials import alpha_profile, alpha_settings, material_settings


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


class AlphaTest(unittest.TestCase):
    def setUp(self):
        self.rdp = SimpleNamespace(g_mdsft_cycletype="G_CYC_1CYCLE", cvg_x_alpha=True,
                                   alpha_cvg_sel=True, set_rendermode=True, force_bl=False,
                                   g_mdsft_alpha_compare="G_AC_NONE")
        self.mat = SimpleNamespace(rdp_settings=self.rdp,
            combiner1=SimpleNamespace(A_alpha="TEXEL0", B_alpha="0", C_alpha="SHADE", D_alpha="0"),
            combiner2=SimpleNamespace(A_alpha="0", B_alpha="0", C_alpha="0", D_alpha="COMBINED"))
        self.tile = SimpleNamespace(tex_format="RGBA16", tex=SimpleNamespace(
            name="Synthetic", as_pointer=lambda: 1))

    def mode(self, profile="binary"):
        return alpha_settings(self.mat, 0, self.tile, {1: profile})["mode"]

    def test_profile(self):
        class Pixels(list):
            def foreach_get(self, target):
                for i, value in enumerate(self):
                    target[i] = value

        for a, expected in [(0, "empty"), (1, "opaque"), (.5, "graded")]:
            pixels = Pixels([1, 0, 0, a])
            image = SimpleNamespace(channels=4, pixels=pixels)
            self.assertEqual(alpha_profile(image), expected)
            pixels.extend([1, 0, 0, 1-a])
            self.assertEqual(alpha_profile(image), "graded" if a == .5 else "binary")

    def test_coverage(self):
        self.assertEqual(self.mode(), "texture-edge")
        for profile in ("empty", "opaque", "graded", "no-alpha"):
            self.assertEqual(self.mode(profile), "opaque")
        self.rdp.alpha_cvg_sel = False
        self.assertEqual(self.mode(), "opaque")
        self.rdp.g_mdsft_alpha_compare = "G_AC_THRESHOLD"
        self.assertEqual(self.mode("graded"), "threshold")

    def test_inheritance(self):
        self.rdp.cvg_x_alpha = False
        self.rdp.set_rendermode = False
        self.assertEqual(self.mode(), "inherited-cutout")
        self.rdp.force_bl = True
        self.assertEqual(self.mode(), "opaque")
        self.rdp.force_bl = False
        self.tile.tex_format = "IA8"
        self.assertEqual(self.mode(), "opaque")

    def test_alpha_inputs(self):
        self.mat.combiner1.B_alpha = "TEXEL0"
        self.assertEqual(self.mode(), "opaque")
        self.mat.combiner1.B_alpha = "0"
        self.rdp.g_mdsft_cycletype = "G_CYC_2CYCLE"
        self.assertEqual(self.mode(), "texture-edge")
        self.mat.combiner2.D_alpha = "TEXEL0"
        self.assertEqual(self.mode(), "opaque")
        self.mat.combiner2.D_alpha = "TEXEL1"
        self.assertEqual(self.mode(), "texture-edge")
