"""Install a local, pinned Three.js release without requiring npm or Node."""
import base64
import hashlib
import io
import json
from pathlib import Path
import shutil
import tarfile
import tempfile
import urllib.request

from lab import DEPS, LOCK

THREE = LOCK["three"]
FILES = (
    "build/three.module.js", "build/three.core.js", "examples/jsm/loaders/GLTFLoader.js",
    "examples/jsm/controls/OrbitControls.js", "examples/jsm/utils/BufferGeometryUtils.js",
    "LICENSE", "package.json",
)
MAX_ARCHIVE = 35 * 1024 * 1024


def install_three(destination=None, archive=None):
    target = Path(destination or DEPS / ("three-" + THREE["version"]))
    if all((target / name).is_file() for name in FILES):
        try:
            manifest = json.loads((target / ".verified.json").read_text())
            if (manifest["integrity"] == THREE["integrity"]
                    and all(hashlib.sha256((target / name).read_bytes()).hexdigest() == manifest["files"][name] for name in FILES)):
                return target
        except (OSError, ValueError, KeyError):
            pass
    if target.exists():
        raise RuntimeError(f"Three.js dependency exists but failed verification: {target}. Move it aside and retry.")
    print(f"Preparing Three.js {THREE['version']}...", flush=True)
    if archive is None:
        with urllib.request.urlopen(THREE["url"], timeout=60) as response:
            archive = response.read(MAX_ARCHIVE + 1)
    if len(archive) > MAX_ARCHIVE:
        raise ValueError("Three.js archive exceeds allowed size")
    digest = "sha512-" + base64.b64encode(hashlib.sha512(archive).digest()).decode()
    if digest != THREE["integrity"]:
        raise ValueError("Three.js archive integrity mismatch")
    target.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=target.parent) as temp:
        stage = Path(temp) / "three"
        stage.mkdir()
        with tarfile.open(fileobj=io.BytesIO(archive), mode="r:gz") as tar:
            for name in FILES:
                member = tar.getmember("package/" + name)
                if not member.isfile() or member.size > 20 * 1024 * 1024:
                    raise ValueError(f"Unexpected Three.js archive entry: {name}")
                path = stage / name
                path.parent.mkdir(parents=True, exist_ok=True)
                with tar.extractfile(member) as src, path.open("wb") as dst:
                    shutil.copyfileobj(src, dst)
        if json.loads((stage / "package.json").read_text())["version"] != THREE["version"]:
            raise ValueError("Three.js package version mismatch")
        (stage / ".verified.json").write_text(json.dumps({
            "integrity": digest,
            "files": {name: hashlib.sha256((stage / name).read_bytes()).hexdigest() for name in FILES},
        }))
        stage.rename(target)
    return target
