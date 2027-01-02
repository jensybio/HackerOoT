import json
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest

from scan import scan, select_models
from viewer_backend import BuildCache, inspect_glb, SHUTDOWN_WARNING, split_warnings
from test_viewer import builder


class ScanTest(unittest.TestCase):
    def test_batch_resume_retry_and_invalidation(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            models = [dict(key=k, name=k, category="NPCs", kind="Skeleton") for k in "abcd"]
            path = root / "report.json"
            def read():
                return json.loads(path.read_text())["models"]

            calls = []
            def convert(folder):
                name = folder.parent.name
                calls.append(name)
                if name == "a" and calls.count("a") == 1:
                    raise RuntimeError("Conversion failed at profile_import (exit 139)")
                info = builder(folder)
                info["glb_metrics"] = inspect_glb(folder / "asset.glb")
                if name == "b":
                    info["warning"] = "Texture missing"
                return info

            jobs = {k: {"clips": []} for k in "abc"}
            caches = SimpleNamespace(jobs=jobs, get={
                k: BuildCache(root / k, lambda: "v1", convert) for k in jobs
            }.__getitem__)
            self.assertEqual(scan(models, caches, path, 2), 1)
            rows = read()
            self.assertEqual(rows["a"]["stage"], "profile_import")
            self.assertEqual(rows["b"]["status"], "warning")
            self.assertEqual(rows["c"]["status"], "pending")
            self.assertEqual(rows["d"]["status"], "blocked")
            models[0].update(name="Renamed")
            models[1].update(category="Other")
            scan(models, caches, path, 2)
            self.assertEqual(read()["a"]["name"], "Renamed")
            self.assertEqual(read()["b"]["category"], "Other")
            self.assertEqual(calls, list("abc"))
            self.assertEqual(scan(models, caches, path, 2, retry=True), 0)
            self.assertEqual(calls, list("abca"))
            caches.get("c").key = lambda: "v2"
            scan(models[2:], caches, path, 1)
            self.assertEqual(calls, list("abcac"))
            self.assertEqual(read()["c"]["fingerprint"], "v2")
            self.assertEqual(read()["a"]["triangles"], 4)
            path.unlink()
            scan(models, caches, path, 3)
            self.assertTrue(read()["b"]["cached"])
            self.assertEqual(calls, list("abcac"))

    def test_previous_combined_warnings(self):
        for message in ("", "Some texture references could not be resolved."):
            info = split_warnings({"warning": (SHUTDOWN_WARNING + " " + message).strip()})
            self.assertEqual(info["backend_warning"], SHUTDOWN_WARNING)
            self.assertEqual(info["warning"], message or None)

    def test_filters(self):
        models = [dict(key="pkg/Skel", name="A", category="Other", kind="Skeleton"),
                  dict(key="pkg/DL", name="B", category="Other", kind="Display list")]
        args = SimpleNamespace(category="other", kind="Skeleton", match="PKG")
        self.assertEqual(list(select_models({"models": models}, args)), models[:1])
