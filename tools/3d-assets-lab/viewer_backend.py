"""Per-model asset cache and background build service, independent of HTTP/UI."""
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
from extractor.shared_textures import checked
from extractor.animation_banks import attach_banks
from extractor.characters import attach_characters
from extractor.targets import DEFAULT_KEY, targets
from probe_worker import inspect_glb

REFERENCE = {"id": "zoraban-girl", "name": "Zoraban Girl", "type": "Skeletal model",
             "source": DEFAULT_ASSET, "skeleton": "gZorabanGirlSkel"}
OVERLAY = "src/overlays/actors/ovl_En_Zoraban_Girl"
CACHE = OUTPUT / "viewer-cache"
ID = re.compile(r"[0-9a-f]{32}\Z")


def fingerprint(repo=REPO, root=ROOT, job=None):
    h = hashlib.sha256(b"3d-assets-lab-preview-materials-v1\0")
    folders = [DEFAULT_ASSET, OVERLAY]
    if job:
        h.update(json.dumps(job, sort_keys=True).encode())
        folders = [job["source"]]
        heads = [job["character"]["head"]["package"]] if job.get("character") else []
        for base in ("assets/objects/", "extracted/ntsc-1.0/assets/objects/"):
            for package in [job["package"], *job.get("banks", []), *heads]:
                folder = base + package
                if folder not in folders and (repo / folder).is_dir():
                    folders.append(folder)
        if job["package"] == "object_zl1":
            xml = "assets/xml/objects/object_zl1.xml"
            if (repo / xml).is_file():
                h.update(hashlib.sha256(checked(repo, xml).read_bytes()).digest())
        if job.get("display_list"):
            h.update(hashlib.sha256((root / "extractor/shared_textures.py").read_bytes()).digest())
            dependencies = {f for tex in job.get("shared_textures", []) for f in tex["files"]}
            if job.get("object_xml"):
                dependencies.add(job["object_xml"])
            for file in sorted(dependencies):
                h.update(file.encode() + b"\0" + hashlib.sha256(checked(repo, file).read_bytes()).digest())
        if job.get("bank_source"):
            table = repo / job["bank_source"]
            if table.is_file() and table.resolve().is_relative_to(repo.resolve()):
                h.update(hashlib.sha256(table.read_bytes()).digest())
        if job["overlay"]:
            folder = "src/overlays/actors/" + job["overlay"]
            if (repo / folder).is_dir():
                folders.append(folder)
    for folder in folders:
        base = repo
        path = base / folder
        if not path.is_dir() or not path.resolve().is_relative_to(repo.resolve()):
            raise FileNotFoundError(f"Missing asset source: {folder}")
        for f in sorted(path.rglob("*")):
            if f.is_file() and f.suffix.lower() in {".c", ".h", ".png", ".inc"}:
                if not f.resolve().is_relative_to(repo.resolve()):
                    raise ValueError("Source outside checkout")
                h.update(f.relative_to(base).as_posix().encode() + b"\0")
                h.update(hashlib.sha256(f.read_bytes()).digest())
    for name in ("dependencies.json", "lab.py", "probe_worker.py", "adapters/fast64.py",
                 "adapters/preview_materials.py", "adapters/flipbooks.py", "extractor/source.py", "extractor/targets.py"):
        h.update(name.encode() + b"\0" + hashlib.sha256((root / name).read_bytes()).digest())
    return h.hexdigest()


REQUIRED_STAGES = (
    "asset_inventory", "bpy", "synthetic_glb", "fast64_registration",
    "oot_initialization", "importer_discovery", "profile_import", "preview_materials", "idle_animation", "asset_glb",
)


SHUTDOWN_WARNING = ("Blender worker received SIGSEGV after completing all conversion gates. "
                    "The finalized GLB was independently rechecked; shutdown cleanup remains unresolved.")


def split_warnings(info):
    """Read both pre-0.0.7.7 combined warnings and current diagnostics."""
    warning = info.get("warning") or ""
    if warning.startswith(SHUTDOWN_WARNING):
        info["backend_warning"] = SHUTDOWN_WARNING
        info["warning"] = warning[len(SHUTDOWN_WARNING):].strip() or None
    return info


def completed_build(folder, exit_code, report, worker_exit, job=None):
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
    backend_warning = None
    if exit_code == 128 + signal.SIGSEGV and raw == -signal.SIGSEGV:
        backend_warning = SHUTDOWN_WARNING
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
    if report.get("target") != job:
        fail("Worker returned the wrong model")
    if not job and (source.get("triangles") != 500 or source.get("bones") != 23):
        fail("Reference geometry/rig mismatch")
    if not source["triangles"] or actual["triangles"] != source["triangles"]:
        fail("Geometry or skin check failed")
    if job and job.get("display_list"):
        if (source["armatures"] or source["bones"] or source["meshes"] != 1 or actual["skins"]
                or actual["skinned_primitives"] or actual["skinned_nodes"] or actual["animations"]
                or stages["idle_animation"]["result"] is not None):
            fail("Unexpected rig or animation in static preview")
    elif not (source["bones"] and actual["skins"] and actual["skinned_primitives"] and actual["skinned_nodes"]):
        fail("Geometry or skin check failed")
    notices = list(stages["preview_materials"]["result"].get("flipbook_warnings", []))
    alpha = stages["preview_materials"]["result"].get("alpha", {})
    missing_masks = sorted(name for name, info in alpha.items()
                           if info["mode"] != "opaque" and name not in actual.get("alpha_masks", []))
    if missing_masks:
        notices.append("GLB missing alpha masks for " + ", ".join(missing_masks))
    if job:
        notices.extend(job.get("bank_warnings", []))
    if not (actual["materials"] and actual["images"] and actual["textured_primitives"]):
        if not job:
            fail("Reference preview has no embedded textures")
        notices.append("No embedded textures. Inspect geometry in Solid mode.")
    if job and stages["preview_materials"]["result"].get("missing_textures"):
        notices.append("Some texture references could not be resolved.")
    idle = stages["idle_animation"]["result"]
    clips = actual["clips"]
    if job and idle and idle.get("warning"):
        notices.append(idle["warning"])
        if not idle.get("clips"):
            idle = None
    if idle:
        expected = idle["clips"] if job else [idle]
        if job:
            allowed = [c["symbol"] for c in job["clips"]]
            symbols = [c["symbol"] for c in expected]
            if not symbols or symbols != [name for name in allowed if name in symbols]:
                fail("Animation belongs to another job or appears twice")
            by_name = {c["name"]: c for c in clips}
            if len(by_name) != len(expected) or set(by_name) != {c["name"] for c in expected}:
                fail(f"Animation names differ: expected {[c['name'] for c in expected]}, got {list(by_name)}")
            clips = [by_name[c["name"]] for c in expected]
        if (actual["animations"] != len(expected) or len(clips) != len(expected)
                or any(c["samples"] != src["frames"] or c["start"] != 0
                       or abs(c["end"] - (src["frames"]-1)/idle["fps"]) > 1e-5
                       for c, src in zip(clips, expected))):
            fail("Animation timing mismatch")
    elif not job or actual["animations"]:
        fail("Unexpected animation state")
    if idle and job and job.get("banks"):
        # Match by C symbol so a skipped clip never shifts later IDs.
        banks = {c["symbol"]: c.get("bank") for c in job["clips"]}
        idle = {**idle, "clips": [{**c, "bank": banks[c["symbol"]]} for c in idle["clips"]]}
    warning = " ".join(notices) or None
    joint_sets = [set(names) for names in actual["joint_names_per_skin"]]
    bone_groups = source.get("bone_names_per_armature", {})
    if (sum(map(len, bone_groups.values())) != source["bones"]
            or not all(any(set(names).issubset(joints) for joints in joint_sets)
                       for names in bone_groups.values())):
        fail("Imported joints missing from exported skin")
    return {"animation": idle, "source_metrics": source, "glb_metrics": actual,
            "timings": {name: stage.get("seconds") for name, stage in stages.items()},
            "export_mode": report["export_mode"], "worker_exit": worker_exit,
            "preview_materials": stages["preview_materials"]["result"],
            "warning": warning, "backend_warning": backend_warning}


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
                self.current = split_warnings(info)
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
                try:
                    inspect_glb(self.model_path(self.current["generation"]))
                    self.error = None
                    return False
                except (OSError, ValueError, KeyError, IndexError, TypeError, struct.error):
                    self.current = None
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
    def build(folder, job=None):
        if not python_path().is_file():
            raise RuntimeError("Blender backend is not installed. Run lab.py setup first (see README).")
        command = [str(python_path()), str(ROOT / "lab.py"), "probe", "--output-dir", str(folder)]
        if job:
            target = folder / "target.json"
            target.write_text(json.dumps(job))
            command.extend(["--job", str(target)])
        limit = 120 + min(480, 10 * len(job["clips"])) if job else 120
        command.extend(["--timeout", str(limit)])
        log = folder / "build.log"
        with log.open("w") as stream:
            result = subprocess.run(command, cwd=ROOT, stdout=stream, stderr=subprocess.STDOUT, timeout=limit + 20)
        try:
            report = json.loads((folder / "probe.json").read_text())
            worker_exit = json.loads((folder / "worker_exit.json").read_text())
        except (OSError, ValueError) as exc:
            raise RuntimeError(f"Missing or incomplete worker report (exit {result.returncode}): {exc}\nLog: {log}") from exc
        return completed_build(folder, result.returncode, report, worker_exit, job)


class ModelCaches:
    """One cache per indexed model. Only one disposable bpy worker at a time."""
    def __init__(self, reference, repo=REPO):
        self.repo = repo
        self.lock = threading.RLock()
        self.caches = {DEFAULT_KEY: reference}
        self.root = reference.path / "models" if reference else None
        self.jobs = {}

    def folder(self, key):
        return self.root / hashlib.sha256(key.encode()).hexdigest()

    def register(self, index):
        jobs = targets(index, self.repo)
        attach_banks(jobs, index, self.repo)
        attach_characters(jobs, self.repo)
        with self.lock:
            self.jobs = jobs
            for model in index["models"]:
                key = model["key"]
                if self.root and key in jobs and (key in self.caches or (self.folder(key)/"current.json").exists()):
                    state = self.get(key).status()
                    model["cache"] = self.brief(state)

    @staticmethod
    def brief(state):
        return dict(cached=bool(state["current"]), warning=(state["current"] or {}).get("warning"),
                    building=state["building"], stale=state["stale"], error=state["error"])

    def get(self, key):
        with self.lock:
            if key == DEFAULT_KEY:
                return self.caches[key]
            job = self.jobs[key]
            cache = self.caches.get(key)
            if not cache or (cache.job != job and not cache.busy):
                cache = BuildCache(self.folder(key), key=lambda: fingerprint(self.repo, job=job),
                                   builder=lambda folder: BuildCache.build(folder, job))
                cache.job = job
                self.caches[key] = cache
            return cache

    def status(self, key):
        with self.lock:
            cache = self.get(key)
            state = cache.status()
            state["key"] = key
            state["asset"] = REFERENCE if key == DEFAULT_KEY else cache.job
            return state

    def request(self, key, force=False):
        with self.lock:
            cache = self.get(key)
            if any(other.busy for other in self.caches.values() if other is not cache):
                return {"busy": True, "error": "Another model is converting. Try again when ready."}, 409
            started = cache.request(force=force)
            return {"started": started, **self.status(key)}, 202 if started else 200
