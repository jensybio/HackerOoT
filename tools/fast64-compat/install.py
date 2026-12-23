"""Install the Hero of Blocks scene export fix for Fast64 2.8.0."""
import argparse
import hashlib
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import zipfile
import warnings

PATCH = Path(__file__).with_name("fast64.patch")


def digest(data):
    return hashlib.sha256(data).hexdigest()


def normalized(data):
    return data.replace(b"\r\n", b"\n")


def locate(path):
    if path:
        root = Path(path).expanduser().resolve()
        if not (root / "fast64_internal/z64/utility.py").is_file():
            raise ValueError("--path should contain fast64_internal/")
        return root
    if sys.platform == "darwin":
        base = Path.home() / "Library/Application Support/Blender"
    elif sys.platform == "win32":
        base = Path(os.environ["APPDATA"]) / "Blender Foundation/Blender"
    else:
        base = Path(os.getenv("XDG_CONFIG_HOME", Path.home() / ".config")) / "blender"
    found = {f.parents[2].resolve() for pattern in ("scripts/addons/*", "extensions/*/*")
             for f in (base / "4.5").glob(pattern + "/fast64_internal/z64/utility.py")}
    if len(found) != 1:
        raise ValueError("Expected one Blender 4.5 installation of Fast64. Specify --path. Found:\n"
                         + "\n".join(map(str, sorted(found))))
    return found.pop()


def replace(file, data):
    with tempfile.NamedTemporaryFile(dir=file.parent, delete=False) as tmp:
        staged = Path(tmp.name)
        try:
            tmp.write(data)
            tmp.close()
            shutil.copymode(file, staged)
            os.replace(staged, file)
        finally:
            staged.unlink(missing_ok=True)


def apply_patch(files, patch):
    # Git only touches a disposable copy. Validate every result before installation.
    with tempfile.TemporaryDirectory() as work:
        for name, data in files.items():
            dest = Path(work, name)
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(normalized(data))
        subprocess.run(["git", "apply", "--no-index", "--whitespace=nowarn", "-"],
                       cwd=work, input=patch, check=True)
        result = {}
        for name, data in files.items():
            updated = Path(work, name).read_bytes()
            if b"\r\n" in data:
                updated = updated.replace(b"\n", b"\r\n")
            result[name] = updated
        return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--path", help="Fast64 add-on directory")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--status", action="store_true")
    group.add_argument("--uninstall", action="store_true")
    args = parser.parse_args()
    root = locate(args.path)
    print("Fast64:", root)
    patch = normalized(PATCH.read_bytes())
    entries = re.findall(rb"^diff --git a/(fast64_internal/z64/[\w/]+\.py) b/\1\n"
                         rb"# sha256 ([a-f0-9]{64}) ([a-f0-9]{64})$", patch, re.M)
    hashes = {p.decode(): (a.decode(), b.decode()) for p, a, b in entries}
    if len(hashes) != 8 or patch.count(b"diff --git ") != len(hashes):
        raise ValueError("Unexpected patch manifest")
    files = {}
    states = set()
    for name, versions in hashes.items():
        path = root / name
        if path.resolve() != path:
            raise ValueError(f"Refusing indirect path: {path}")
        files[name] = path.read_bytes()
        actual = digest(normalized(files[name]))
        if actual not in versions:
            raise ValueError(f"Unsupported version or local edits in {name}. No changes made.")
        states.add(versions.index(actual))
    if len(states) != 1:
        raise ValueError("Mixed patched and unpatched files. No changes made.")
    installed = states.pop()
    backup = Path.home() / ".hob-fast64" / (digest(os.fsencode(root))[:20] + ".zip")
    print("Installed" if installed else "Supported, unpatched")
    if installed:
        print("Backup:", backup if backup.exists() else "missing")
    if args.status or (installed and not args.uninstall) or (not installed and args.uninstall):
        return

    if args.uninstall:
        with zipfile.ZipFile(backup) as archive:
            updated = {name: archive.read(name) for name in files}
    else:
        updated = apply_patch(files, patch)
    for name, data in updated.items():
        if digest(normalized(data)) != hashes[name][1 - installed]:
            raise ValueError(f"Unexpected result for {name}. No changes made.")
        with warnings.catch_warnings():
            # Fast64 2.8.0 has a legacy regex escape in spec.py.
            warnings.filterwarnings("ignore", "invalid escape sequence", SyntaxWarning)
            compile(data, name, "exec")

    if not args.uninstall:
        backup.parent.mkdir(parents=True, exist_ok=True)
        if not backup.exists():
            with zipfile.ZipFile(backup, "x", zipfile.ZIP_DEFLATED) as archive:
                for name, data in files.items():
                    archive.writestr(name, data)
        with zipfile.ZipFile(backup) as archive:
            if any(archive.read(k) != v for k, v in files.items()):
                raise ValueError(f"Older backup differs. Move it aside first: {backup}")
        print("Backup:", backup)

    written = []
    try:
        for name, data in updated.items():
            path = root / name
            if path.read_bytes() != files[name]:
                raise ValueError(f"File changed during operation: {path}")
            replace(path, data)
            written.append(name)
            if path.read_bytes() != data:
                raise ValueError(f"Write verification failed: {path}")
    except BaseException:
        for name in reversed(written):
            replace(root / name, files[name])
        raise
    print("Restored original Fast64 files." if args.uninstall else "Installed HoB compatibility patch.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, SyntaxError, zipfile.BadZipFile, subprocess.CalledProcessError) as err:
        sys.exit(f"Fast64 compatibility: {err}")
