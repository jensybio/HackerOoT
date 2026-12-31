"""Reference asset cache and background build service, independent of HTTP/UI."""
import hashlib
import json
import re
import struct
import subprocess
import threading
import uuid
from pathlib import Path

from lab import ROOT, REPO, OUTPUT, python_path
from extractor.source import DEFAULT_ASSET
from probe_worker import inspect_glb

REFERENCE = {"id": "zoraban-girl", "name": "Zoraban Girl", "type": "Skeletal model",
             "source": DEFAULT_ASSET, "skeleton": "gZorabanGirlSkel"}
OVERLAY = "src/overlays/actors/ovl_En_Zoraban_Girl"
CACHE = OUTPUT / "viewer-cache"
ID = re.compile(r"[0-9a-f]{32}\Z")


def fingerprint(repo=REPO, root=ROOT):
    h = hashlib.sha256(b"3d-assets-lab-geometry-v1\0")
    for base, folder in [(repo, DEFAULT_ASSET), (repo, OVERLAY)]:
        path = base / folder
        if not path.is_dir():
            raise FileNotFoundError(f"Missing reference source: {folder}")
        for f in sorted(path.rglob("*")):
            if f.is_file() and f.suffix.lower() in {".c", ".h", ".png", ".inc"}:
                h.update(f.relative_to(base).as_posix().encode() + b"\0")
                h.update(hashlib.sha256(f.read_bytes()).digest())
    for name in ("dependencies.json", "lab.py", "probe_worker.py", "adapters/fast64.py", "extractor/source.py"):
        h.update(name.encode() + b"\0" + hashlib.sha256((root / name).read_bytes()).digest())
    return h.hexdigest()


class BuildCache:
    def __init__(self, path=CACHE, key=fingerprint, builder=None):
        self.path = Path(path)
        self.key = key
        self.builder = builder or self.build
        self.lock = threading.Lock()
        self.current = None
        self.busy = False
        self.error = None
        self.thread = None
        self.path.mkdir(parents=True, exist_ok=True)
        try:
            info = json.loads((self.path / "current.json").read_text())
            if ID.fullmatch(info["generation"]) and self.model_path(info["generation"]).is_file():
                inspect_glb(self.model_path(info["generation"]))
                self.current = info
        except (OSError, ValueError, KeyError, TypeError, struct.error):
            pass

    def model_path(self, generation):
        if not isinstance(generation, str) or not ID.fullmatch(generation):
            raise ValueError("Invalid asset generation")
        return self.path / generation / "asset.glb"

    def status(self):
        with self.lock:
            try:
                stale = self.current is not None and self.current["fingerprint"] != self.key()
                source_error = None
            except (OSError, ValueError) as exc:
                stale, source_error = bool(self.current), str(exc)
            return {"asset": REFERENCE, "current": self.current, "building": self.busy,
                    "stale": stale, "error": self.error or source_error}

    def request(self, force=False):
        with self.lock:
            if self.busy:
                return False
            try:
                key = self.key()
            except (OSError, ValueError) as exc:
                self.error = str(exc)
                return False
            if not force and self.current and self.current["fingerprint"] == key:
                return False
            self.busy, self.error = True, None
            self.thread = threading.Thread(target=self._run, args=(key,), daemon=True)
            self.thread.start()
            return True

    def _run(self, key):
        generation = uuid.uuid4().hex
        folder = self.path / generation
        try:
            folder.mkdir()
            info = self.builder(folder)
            if self.key() != key:
                raise RuntimeError("Source changed during conversion; rebuild again.")
            inspect_glb(folder / "asset.glb")
            info = {**info, "fingerprint": key, "generation": generation}
            with self.lock:
                temp = self.path / "current.tmp"
                temp.write_text(json.dumps(info, indent=2))
                temp.replace(self.path / "current.json")
                self.current = info
        except Exception as exc:
            with self.lock:
                self.error = str(exc)
        finally:
            with self.lock:
                self.busy = False

    @staticmethod
    def build(folder):
        if not python_path().is_file():
            raise RuntimeError("Blender backend is not installed. Run lab.py setup first (see README).")
        command = [str(python_path()), str(ROOT / "lab.py"), "probe", "--output-dir", str(folder)]
        log = folder / "build.log"
        with log.open("w") as stream:
            result = subprocess.run(command, cwd=ROOT, stdout=stream, stderr=subprocess.STDOUT, timeout=140)
        report = json.loads((folder / "probe.json").read_text())
        if result.returncode or report["stages"].get("asset_glb", {}).get("status") != "pass":
            stages = report["stages"]
            last = list(stages.items())[-1] if stages else ("startup", {})
            raise RuntimeError(f"Conversion failed at {last[0]} (exit {result.returncode}). "
                               f"{last[1].get('error', '')[-1200:]}\nLog: {log}")
        return {"source_metrics": report["stages"]["profile_import"]["result"],
                "glb_metrics": {k:v for k,v in report["stages"]["asset_glb"]["result"].items() if k != "file"},
                "timings": {name: stage.get("seconds") for name, stage in report["stages"].items()},
                "export_mode": report["export_mode"]}
