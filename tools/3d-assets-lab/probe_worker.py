"""One disposable bpy process; record each gate before proceeding."""
import argparse
import json
from pathlib import Path
import struct
import time
import traceback

from lab import REPO, FAST64, OUTPUT, LOCK, run
from extractor.source import asset_inventory
from adapters import fast64

REPORT = OUTPUT / "probe.json"


def save_report(report):
    temporary = REPORT.with_suffix(".json.tmp")
    temporary.write_text(json.dumps(report, indent=2) + "\n")
    temporary.replace(REPORT)


def record(report, stage, fn):
    start = time.perf_counter()
    report["stages"][stage] = {"status": "running"}
    save_report(report)
    print(f"[3D Assets Lab] {stage} ...", flush=True)
    try:
        report["stages"][stage] = {"status": "pass", "result": fn()}
    except Exception:
        report["stages"][stage] = {"status": "fail", "error": traceback.format_exc()}
    entry = report["stages"][stage]
    entry["seconds"] = round(time.perf_counter() - start, 4)
    save_report(report)
    print(f"[3D Assets Lab] {stage}: {entry['status']} ({entry['seconds']}s)", flush=True)
    if entry["status"] == "fail":
        print(entry["error"], flush=True)
    return entry["status"] == "pass"


def inspect_glb(path: Path):
    """Check container header and summarize actual exported primitives and skins."""
    with path.open("rb") as f:
        magic, version, length = struct.unpack("<4sII", f.read(12))
        if (magic, version, length) != (b"glTF", 2, path.stat().st_size):
            raise ValueError("Invalid GLB header")
        size, kind = struct.unpack("<I4s", f.read(8))
        if kind != b"JSON" or size > length - 20:
            raise ValueError("Missing or invalid GLB JSON chunk")
        data = json.loads(f.read(size))
    meshes = data.get("meshes", [])
    if not meshes:
        raise ValueError("GLB contains no meshes")
    triangles = 0
    vertices = 0
    skin_primitives = 0
    for mesh in meshes:
        for primitive in mesh.get("primitives", []):
            attributes = primitive["attributes"]
            count = data["accessors"][attributes["POSITION"]]["count"]
            vertices += count
            if primitive.get("mode", 4) == 4:
                triangles += data["accessors"][primitive["indices"]]["count"] // 3 if "indices" in primitive else count // 3
            if "JOINTS_0" in attributes and "WEIGHTS_0" in attributes:
                skin_primitives += 1
    skins = data.get("skins", [])
    skinned_nodes = sum("skin" in n and "mesh" in n for n in data.get("nodes", []))
    return {"bytes": length, "meshes": len(meshes), "triangles": triangles,
            "vertices": vertices, "skins": len(skins), "joints_per_skin": [len(s["joints"]) for s in skins],
            "skinned_primitives": skin_primitives, "skinned_nodes": skinned_nodes,
            "materials": len(data.get("materials", [])), "animations": len(data.get("animations", []))}


def scene_metrics(bpy):
    meshes = [obj for obj in bpy.context.scene.objects if obj.type == "MESH"]
    armatures = [obj for obj in bpy.context.scene.objects if obj.type == "ARMATURE"]
    if not meshes or not any(obj.data.polygons for obj in meshes):
        raise RuntimeError("Import produced no polygonal mesh")
    for obj in meshes:
        obj.data.calc_loop_triangles()
    return {"meshes": len(meshes), "vertices": sum(len(o.data.vertices) for o in meshes),
            "polygons": sum(len(o.data.polygons) for o in meshes),
            "triangles": sum(len(o.data.loop_triangles) for o in meshes),
            "armatures": len(armatures), "bones": sum(len(o.data.bones) for o in armatures),
            "bones_per_armature": {o.name: len(o.data.bones) for o in armatures},
            "materials": sorted({m.name for o in meshes for m in o.data.materials if m}),
            "actions": len(bpy.data.actions)}


def export_glb(bpy, path: Path, expected=None):
    """Geometry-only export; detach slots in the disposable worker after metrics."""
    # Also clear slots explicitly: even an exporter set to NONE may inspect
    # material nodes for vertex color/UV choices. Never change the source files.
    for obj in bpy.context.scene.objects:
        if obj.type == "MESH":
            obj.data.materials.clear()
    partial = path.with_name(path.stem + ".partial.glb")
    partial.unlink(missing_ok=True)
    path.unlink(missing_ok=True)
    result = bpy.ops.export_scene.gltf(
        filepath=str(partial), export_format="GLB",
        export_materials="NONE", export_animations=False, export_skins=True,
    )
    if "FINISHED" not in result:
        raise RuntimeError(f"GLB exporter returned {result}")
    metrics = inspect_glb(partial)
    if metrics["materials"] or metrics["triangles"] == 0:
        raise ValueError("Expected nonempty geometry without materials")
    if expected:
        if metrics["triangles"] != expected["triangles"]:
            raise ValueError(f"Triangle count mismatch: {metrics['triangles']} vs {expected['triangles']}")
        if expected["armatures"] and not (
            metrics["skins"] and metrics["skinned_primitives"] and metrics["skinned_nodes"]
            and max(metrics["joints_per_skin"], default=0) > 0
        ):
            raise ValueError("Imported armature missing from exported skin")
    partial.replace(path)
    return {"file": str(path), **metrics}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--profile", type=Path)
    parser.add_argument("--discover-only", action="store_true")
    args = parser.parse_args()
    OUTPUT.mkdir(exist_ok=True)
    report = {"version": "0.0.1", "export_mode": "geometry-only", "stages": {}, "asset_import": "not tested"}
    for stale in ("smoke.glb", "asset.glb", "smoke.partial.glb", "asset.partial.glb"):
        (OUTPUT / stale).unlink(missing_ok=True)
    save_report(report)
    record(report, "asset_inventory", lambda: asset_inventory(REPO))

    def load_bpy():
        global bpy
        import bpy
        if tuple(bpy.app.version) != tuple(map(int, LOCK["bpy"].split("."))):
            raise RuntimeError(f"Wrong Blender version: {bpy.app.version_string}")
        bpy.ops.wm.read_factory_settings(use_empty=True)
        return {"version": bpy.app.version_string, "background": bpy.app.background,
                "binary_path": bpy.app.binary_path, "module": bpy.__file__}
    if not record(report, "bpy", load_bpy):
        return 1

    def smoke():
        mesh = bpy.data.meshes.new("LabSmoke")
        mesh.from_pydata([(0, 0, 0), (1, 0, 0), (0, 1, 0)], [], [(0, 1, 2)])
        mesh.update()
        obj = bpy.data.objects.new("LabSmoke", mesh)
        bpy.context.scene.collection.objects.link(obj)
        result = export_glb(bpy, OUTPUT / "smoke.glb", scene_metrics(bpy))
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
    if not record(report, "oot_initialization", lambda: fast64.configure_oot(bpy, REPO)):
        return 1
    if not record(report, "importer_discovery", lambda: {
        "operators": fast64.describe_importers(bpy),
        "scene_settings": fast64.describe_scene_settings(bpy),
    }):
        return 1
    if args.discover_only:
        report["asset_import"] = "not requested"
        save_report(report)
        return 0

    def import_asset():
        profile = json.loads(args.profile.read_text()) if args.profile else fast64.reference_profile(REPO)
        fast64.import_with_profile(bpy, profile)
        metrics = scene_metrics(bpy)
        if args.profile is None and (metrics["triangles"] != 500 or not metrics["bones"]):
            raise ValueError(f"Reference geometry/rig mismatch: {metrics}")
        return metrics

    report["asset_import"] = "in progress"
    ok = record(report, "profile_import", import_asset)
    if ok:
        metrics = report["stages"]["profile_import"]["result"]
        print(f"[3D Assets Lab] Imported: {metrics['triangles']} triangles, {metrics['vertices']} vertices, "
              f"{metrics['bones']} bones, {len(metrics['materials'])} materials", flush=True)
        report["asset_import"] = "imported; export in progress"
        ok = record(report, "asset_glb", lambda: export_glb(bpy, OUTPUT / "asset.glb", metrics))
    report["asset_import"] = "geometry exported; fidelity unverified" if ok else "failed"
    save_report(report)
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
