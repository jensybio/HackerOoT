"""3D Assets Lab 0.0.1: isolated setup and compatibility diagnostics."""
import argparse
import json
import os
from pathlib import Path
import platform
import subprocess
import sys
import venv

from extractor.source import DEFAULT_ASSET, asset_inventory

ROOT = Path(__file__).resolve().parent
REPO = ROOT.parent.parent
DEPS = ROOT / "dependencies"
ENV = DEPS / "venv"
FAST64 = DEPS / "fast64"
OUTPUT = ROOT / "output"
LOCK = json.loads((ROOT / "dependencies.json").read_text())


def run(*args, **kwargs):
    return subprocess.run([str(a) for a in args], check=True, **kwargs)


def python_path():
    return ENV / "bin" / "python"


def setup():
    if sys.version_info[:2] != (3, 11):
        raise SystemExit("Setup requires CPython 3.11 (python3.11 lab.py setup).")
    if (platform.system(), platform.machine()) not in {
        ("Darwin", "arm64"), ("Linux", "x86_64"),
    }:
        raise SystemExit("Initial targets: macOS ARM64 and Linux/WSL x86_64.")
    DEPS.mkdir(exist_ok=True)
    if not python_path().exists():
        venv.EnvBuilder(with_pip=True).create(ENV)
    run(python_path(), "-m", "pip", "install", "-r", ROOT / "requirements.txt")
    if not FAST64.exists():
        run("git", "init", FAST64)
        run("git", "-C", FAST64, "remote", "add", "origin", LOCK["fast64"]["url"])
    status = run("git", "-C", FAST64, "status", "--porcelain", capture_output=True, text=True)
    if status.stdout.strip():
        raise SystemExit("Local Fast64 dependency has changes; preserve them before setup.")
    run("git", "-C", FAST64, "fetch", "--depth=1", LOCK["fast64"]["url"], LOCK["fast64"]["commit"])
    run("git", "-C", FAST64, "checkout", "--detach", LOCK["fast64"]["commit"])
    run(python_path(), "-m", "pip", "check")
    print("Dependency setup complete. Run lab.py probe.")


def probe(profile, discover_only=False, timeout=120, output_dir=None, job=None):
    if not python_path().is_file():
        raise SystemExit("Missing local Python environment. Run setup first.")
    OUTPUT.mkdir(exist_ok=True)
    # Isolate Blender preferences, extensions and scripts from user installations.
    env = os.environ.copy()
    for key in list(env):
        if key.startswith("BLENDER_USER_") or key in {"PYTHONPATH", "PYTHONHOME"}:
            env.pop(key)
    for name in ("CONFIG", "SCRIPTS", "DATAFILES", "EXTENSIONS"):
        folder = DEPS / "blender-user" / name.lower()
        folder.mkdir(parents=True, exist_ok=True)
        env[f"BLENDER_USER_{name}"] = str(folder)
    env["PYTHONNOUSERSITE"] = "1"
    command = [python_path(), ROOT / "probe_worker.py"]
    if output_dir is not None:
        command.extend(["--output-dir", Path(output_dir).resolve()])
    if job:
        command.extend(["--job", Path(job).resolve()])
    if profile:
        command.extend(["--profile", Path(profile).resolve()])
    if discover_only:
        command.append("--discover-only")
    env["PYTHONUNBUFFERED"] = "1"
    report_dir = Path(output_dir).resolve() if output_dir else OUTPUT
    report_dir.mkdir(parents=True, exist_ok=True)
    exit_path = report_dir / "worker_exit.json"
    exit_path.unlink(missing_ok=True)
    raw_returncode = None
    timed_out = False
    try:
        result = subprocess.run([str(a) for a in command], env=env, cwd=ROOT, timeout=timeout)
    except subprocess.TimeoutExpired:
        print(f"Probe timed out after {timeout}s. Last stage is in the diagnostic report.")
        timed_out = True
        returncode = 124
    else:
        raw_returncode = result.returncode
        # Preserve signal semantics instead of wrapping -11 into exit 245.
        returncode = 128 - raw_returncode if raw_returncode < 0 else raw_returncode
        if raw_returncode < 0:
            print(f"Blender worker terminated by signal {-raw_returncode} (exit {returncode}).", flush=True)
    exit_path.write_text(json.dumps({"raw_returncode": raw_returncode, "exit_code": returncode,
                                    "timed_out": timed_out}) + "\n")
    print(f"Diagnostic report: {report_dir / 'probe.json'}")
    return returncode


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("setup")
    sub.add_parser("index", help="Print the read-only library report as JSON")
    inv = sub.add_parser("inventory")
    inv.add_argument("--asset", default=DEFAULT_ASSET)
    p = sub.add_parser("probe")
    group = p.add_mutually_exclusive_group()
    group.add_argument("--job", type=Path, help=argparse.SUPPRESS)
    group.add_argument("--profile", help="Explicit Fast64 import profile JSON")
    group.add_argument("--discover-only", action="store_true", help="Stop after importer discovery")
    p.add_argument("--output-dir", type=Path, help=argparse.SUPPRESS)
    p.add_argument("--timeout", type=int, default=120, help="Worker time limit in seconds (default: 120)")
    args = parser.parse_args()
    if args.command == "setup":
        setup()
    elif args.command == "index":
        from extractor.library import discover
        print(json.dumps(discover(REPO), indent=2))
    elif args.command == "inventory":
        print(json.dumps(asset_inventory(REPO, args.asset), indent=2))
    else:
        if args.timeout <= 0:
            parser.error("--timeout must be positive")
        return probe(args.profile, args.discover_only, args.timeout, args.output_dir, args.job)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
