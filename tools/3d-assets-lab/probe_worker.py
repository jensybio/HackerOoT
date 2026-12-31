"""One disposable bpy process; record each gate before proceeding."""
import argparse
import json
from pathlib import Path
import struct
import traceback

from lab import REPO, ROOT, FAST64, OUTPUT, LOCK, run
from extractor.source import asset_inventory
from adapters import fast64

REPORT = OUTPUT / "probe.json"


def record(report, stage, fn):
    try:
        report["stages"][stage] = {"status": "pass", "result": fn()}
    except Exception:
        report["stages"][stage] = {"status": "fail", "error": traceback.format_exc()}
    REPORT.write_text(json.dumps(report, indent=2) + "\n")
    return report["stages"][stage]["status"] == "pass"


def export_glb(bpy, path: Path):
    path.unlink(missing_ok=True)
    result = bpy.ops.export_scene.gltf(filepath=str(path), export_format="GLB")
    if "FINISHED" not in result:
        raise RuntimeError(f"GLB exporter returned {result}")
    with path.open("rb") as f:
        magic, version, length = struct.unpack("<4sII", f.read(12))
        if (magic, version, length) != (b"glTF", 2, path.stat().st_size):
            raise ValueError("Invalid GLB header")
        size, kind = struct.unpack("<I4s", f.read(8))
        if kind != b"JSON":
            raise ValueError("Missing GLB JSON chunk")
        data = json.loads(f.read(size))
    if not data.get("meshes"):
        raise ValueError("GLB contains no meshes")
    return {"file": str(path), "bytes": length, "meshes": len(data["meshes"])}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--profile", type=Path)
    args = parser.parse_args()
    OUTPUT.mkdir(exist_ok=True)
    report = {"version": "0.0.1", "stages": {}, "asset_import": "not tested"}
    for stale in ("smoke.glb", "asset.glb"):
        (OUTPUT / stale).unlink(missing_ok=True)
    REPORT.write_text(json.dumps(report, indent=2))
    record(report, "asset_inventory", lambda: asset_inventory(REPO))

    def load_bpy():
        global bpy
        import bpy
        if bpy.app.version_string != LOCK["bpy"]:
            # app.version_string can include build suffix; tuple is authoritative.
            if tuple(bpy.app.version) != tuple(map(int, LOCK["bpy"].split("."))):
                raise RuntimeError(f"Wrong Blender version: {bpy.app.version_string}")
        bpy.ops.wm.read_factory_settings(use_empty=True)
        return {"version": bpy.app.version_string, "background": bpy.app.background,
                "binary_path": bpy.app.binary_path, "module": bpy.__file__}
    if not record(report, "bpy", load_bpy):
        return 1

    def smoke():
        # Original synthetic triangle, independent of game assets and Fast64.
        mesh = bpy.data.meshes.new("LabSmoke")
        mesh.from_pydata([(0, 0, 0), (1, 0, 0), (0, 1, 0)], [], [(0, 1, 2)])
        mesh.update()
        obj = bpy.data.objects.new("LabSmoke", mesh)
        bpy.context.scene.collection.objects.link(obj)
        result = export_glb(bpy, OUTPUT / "smoke.glb")
        bpy.data.objects.remove(obj, do_unlink=True)
        bpy.data.meshes.remove(mesh)
        return result
    if not record(report, "synthetic_glb", smoke):
        return 1

    def register():
        sha = run("git", "-C", FAST64, "rev-parse", "HEAD", capture_output=True, text=True).stdout.strip()
        if sha != LOCK["fast64"]["commit"]:
            raise RuntimeError(f"Fast64 commit mismatch: {sha}")
        addon = fast64.load_and_register(FAST64)
        return {"commit": sha, "module": addon.__file__}
    if not record(report, "fast64_registration", register):
        return 1
    if not record(report, "importer_discovery", lambda: {
        "operators": fast64.describe_importers(bpy),
        "scene_settings": fast64.describe_scene_settings(bpy),
    }):
        return 1

    if args.profile is None:
        report["asset_import"] = "blocked pending verified RNA import profile"
        REPORT.write_text(json.dumps(report, indent=2))
        return 2

    def import_asset():
        profile = json.loads(args.profile.read_text())
        fast64.import_with_profile(bpy, profile)
        meshes = [obj for obj in bpy.context.scene.objects if obj.type == "MESH"]
        if not meshes or not any(obj.data.polygons for obj in meshes):
            raise RuntimeError("Import produced no polygonal mesh")
        return {"meshes": len(meshes), "polygons": sum(len(obj.data.polygons) for obj in meshes),
                "armatures": sum(obj.type == "ARMATURE" for obj in bpy.context.scene.objects),
                "materials": sorted({mat.name for obj in meshes for mat in obj.data.materials if mat}),
                "actions": len(bpy.data.actions)}
    ok = record(report, "profile_import", import_asset)
    if ok:
        ok = record(report, "asset_glb", lambda: export_glb(bpy, OUTPUT / "asset.glb"))
    report["asset_import"] = "exported; fidelity unverified" if ok else "failed"
    REPORT.write_text(json.dumps(report, indent=2))
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
