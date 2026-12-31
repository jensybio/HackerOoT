"""Reference asset cache and background build service, independent of HTTP/UI."""
import hashlib
import json
import re
import signal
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
    h = hashlib.sha256(b"3d-assets-lab-preview-materials-v1\0")
    for base, folder in [(repo, DEFAULT_ASSET), (repo, OVERLAY)]:
        path = base / folder
        if not path.is_dir():
            raise FileNotFoundError(f"Missing reference source: {folder}")
        for f in sorted(path.rglob("*")):
            if f.is_file() and f.suffix.lower() in {".c", ".h", ".png", ".inc"}:
                h.update(f.relative_to(base).as_posix().encode() + b"\0")
                h.update(hashlib.sha256(f.read_bytes()).digest())
    for name in ("dependencies.json", "lab.py", "probe_worker.py", "adapters/fast64.py",
                 "adapters/preview_materials.py", "extractor/source.py"):
        h.update(name.encode() + b"\0" + hashlib.sha256((root / name).read_bytes()).digest())
    return h.hexdigest()


REQUIRED_STAGES = (
    "asset_inventory", "bpy", "synthetic_glb", "fast64_registration",
    "oot_initialization", "importer_discovery", "profile_import", "preview_materials", "idle_animation", "asset_glb",
)


def completed_build(folder, exit_code, report, worker_exit):
    """Allow only an observed shutdown SIGSEGV after a fully verified export."""
    stages = report.get("stages", {})
    last = list(stages.items())[-1] if stages else ("startup", {})
    log = folder / "build.log"
    def fail(reason):
        raise RuntimeError(f"Conversion failed at {last[0]} (exit {exit_code}): {reason}\n"
                           f"{last[1].get('error', '')[-1200:]}\nLog: {log}")

    if (report.get("asset_import") != "preview exported; fidelity unverified"
            or report.get("export_mode") != "preview-materials"
            or any(stages.get(name, {}).get("status") != "pass" for name in REQUIRED_STAGES)):
        fail("Worker did not finalize all conversion gates")
    if (worker_exit.get("exit_code") != exit_code or worker_exit.get("timed_out") is not False):
        fail("Worker exit metadata is missing or inconsistent")
    raw = worker_exit.get("raw_returncode")
    warning = None
    if exit_code == 128 + signal.SIGSEGV and raw == -signal.SIGSEGV:
        warning = ("Blender worker received SIGSEGV after completing all conversion gates. "
                   "The finalized GLB was independently rechecked; shutdown cleanup remains unresolved.")
    elif exit_code != 0 or raw != 0:
        fail(f"Unexpected worker exit status {raw}")

    source = stages["profile_import"]["result"]
    recorded = {k:v for k,v in stages["asset_glb"]["result"].items() if k != "file"}
    try:
        actual = inspect_glb(folder / "asset.glb")
    except (OSError, ValueError, KeyError, IndexError, TypeError, struct.error) as exc:
        fail(f"Final GLB could not be rechecked: {exc}")
    if actual != recorded:
        fail("Final GLB metrics differ from the worker report")
    if (source.get("triangles") != 500 or source.get("bones") != 23
            or actual["triangles"] != source["triangles"]
            or not actual["skins"] or not actual["skinned_primitives"] or not actual["skinned_nodes"]):
        fail("Reference geometry or skin check failed")
    if not (actual["materials"] and actual["images"] and actual["textured_primitives"]):
        fail("Preview did not export any textured primitives with embedded images")
    idle = stages["idle_animation"]["result"]
    clips = actual["clips"]
    if (actual["animations"] != 1 or len(clips) != 1 or clips[0]["samples"] != idle["frames"]
            or clips[0]["start"] != 0 or abs(clips[0]["end"] - (idle["frames"]-1)/idle["fps"]) > 1e-5):
        fail(f"Idle joint animation timing mismatch: {clips}")
    joint_sets = [set(names) for names in actual["joint_names_per_skin"]]
    bone_groups = source.get("bone_names_per_armature", {})
    if (sum(map(len, bone_groups.values())) != 23
            or not all(any(set(names).issubset(joints) for joints in joint_sets)
                       for names in bone_groups.values())):
        fail("Reference joints missing from exported skin")
    return {"animation": idle, "source_metrics": source, "glb_metrics": actual,
            "timings": {name: stage.get("seconds") for name, stage in stages.items()},
            "export_mode": report["export_mode"], "worker_exit": worker_exit,
            "preview_materials": stages["preview_materials"]["result"],
            "warning": warning}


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
        except (OSError, ValueError, KeyError, IndexError, TypeError, struct.error):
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
        try:
            report = json.loads((folder / "probe.json").read_text())
            worker_exit = json.loads((folder / "worker_exit.json").read_text())
        except (OSError, ValueError) as exc:
            raise RuntimeError(f"Missing or incomplete worker report (exit {result.returncode}): {exc}\nLog: {log}") from exc
        return completed_build(folder, result.returncode, report, worker_exit)
