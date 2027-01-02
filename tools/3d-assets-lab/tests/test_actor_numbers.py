import unittest
from pathlib import Path
from tempfile import TemporaryDirectory

from extractor.animation_banks import actor_numbers, attach_banks


class Numbering(unittest.TestCase):
    def test_duplicates_gaps_and_comments(self):
        code = """static AnimationInfo sAnimationInfo[] = {
            /* 0 */ { &idle, 1, 0 }, { &skipped, 1, 0 },
            { &laugh, 1, 0 }, { &idle, 1, -8 },
        };"""
        self.assertEqual(actor_numbers(code, {"idle", "laugh"}), {"idle": [0, 3], "laugh": [2]})

    def test_ambiguous_or_unsupported_tables(self):
        entries = "AnimationHeader* a[] = { NULL, &pause };"
        self.assertEqual(actor_numbers(entries, {"pause"}), {"pause": [1]})
        self.assertEqual(actor_numbers(entries + " AnimationHeader* b[]={ &pause };", {"pause"}), {})
        self.assertEqual(actor_numbers("AnimationInfo a[]={ MACRO(X), {&pause, 0} };", {"pause"}), {})


class SharedBanks(unittest.TestCase):
    def setUp(self):
        temp = TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)

    def actor(self, name, source):
        path = self.root / "src/overlays/actors" / ("ovl_" + name) / ("z_" + name.lower() + ".c")
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(source)

    def resolve(self, keys, bank, symbols):
        jobs = {key: dict(overlay="ovl_En_Zl4" if key.startswith("object_zl4/") else None,
                          clips=[dict(symbol="Local")]) for key in keys}
        models = [dict(key=k, related=[k.split("/")[0]]) for k in keys]
        items = [dict(group="Animations", name=s, defined=True, type="AnimationHeader",
                      files=[f"assets/objects/{bank}/data.c"]) for s in symbols]
        attach_banks(jobs, dict(models=models, objects=[dict(name=bank, resources=items)]), self.root)
        for model in models:
            if "banks" in jobs[model["key"]]:
                self.assertEqual(model["related"][1:], [bank])
        return jobs

    def test_shared_body_slots_and_missing_references(self):
        self.actor("En_Ko", "AnimationInfo sAnimationInfo[]={{&Walk,1},{&Missing,1},"
                   "{&gKokiriIdleAnim,1},{&Walk,2}};")
        self.actor("En_Hy", "AnimationInfo sAnimationInfo[]={{&Wave,1}};")
        self.actor("En_Niw_Lady", "/* &gObjOsAnim_0000 */ foo(&gObjOsAnim_07D0);")
        keys = ["object_km1/gKm1Skel", "object_kw1/gKw1Skel", "object_aob/gHylianWoman1Skel",
                "object_ane/gCuccoLadySkel", "object_km1/Another"]
        jobs = self.resolve(keys, "object_os_anime",
                            ["Walk","Wave","gKokiriIdleAnim","gObjOsAnim_0000","gObjOsAnim_07D0"])
        for key in keys[:2]:
            clips = jobs[key]["clips"]
            self.assertEqual([c["symbol"] for c in clips], ["Local", "gKokiriIdleAnim", "Walk"])
            self.assertEqual(clips[-1]["actor_indices"], [0, 3])
            self.assertEqual(clips[1]["actor_indices"], [2])
            self.assertIn("Missing", jobs[key]["bank_warnings"][0])
        self.assertEqual([c["symbol"] for c in jobs[keys[2]]["clips"]], ["Local","Wave"])
        self.assertEqual([c["symbol"] for c in jobs[keys[3]]["clips"]], ["Local","gObjOsAnim_07D0"])
        self.assertNotIn("banks", jobs[keys[4]])

    def test_cutscene_roles_preserve_local_numbering(self):
        names = ["object_opening_demo1_Anim_" + suffix for suffix in
                 ("000450","001410","00420C","0048FC","00504C","0029CC","002574","FFFFFF")]
        self.actor("En_Viewer", ", ".join("&" + name for name in names))
        self.actor("En_Zl4", "AnimationInfo table[]={{NULL,0},{&Local,1}};")
        keys = ["object_zl4/gChildZeldaSkel","object_im/gImpaSkel","object_zl1/gChildZelda1Skel"]
        jobs = self.resolve(keys, "object_opening_demo1", names)
        self.assertEqual(jobs[keys[0]]["clips"][0]["actor_indices"], [1])
        for key, expected in zip(keys, [names[:5],names[5:7],[]]):
            self.assertEqual({c["symbol"] for c in jobs[key]["clips"][1:]}, set(expected))
        missing = self.resolve(keys, "object_opening_demo1", [])
        self.assertTrue(missing[keys[0]]["bank_warnings"])
        self.assertEqual(len(missing[keys[0]]["clips"]), 1)

    def test_missing_actor_does_not_import_entire_bank(self):
        key = "object_km1/gKm1Skel"
        job = self.resolve([key], "object_os_anime", ["Walk"])[key]
        self.assertTrue(job["bank_warnings"])
        self.assertEqual(job["clips"], [dict(symbol="Local")])
