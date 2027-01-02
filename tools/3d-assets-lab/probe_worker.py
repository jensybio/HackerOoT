"""One disposable bpy process; record each gate before proceeding."""
import argparse
import json
from pathlib import Path
import struct
import time
import traceback

from lab import REPO, FAST64, OUTPUT, LOCK, run
from extractor.source import asset_inventory
from adapters import fast64, flipbooks, preview_materials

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
    textured_primitives = 0
    materials = data.get("materials", [])
    masks = [m.get("name", "") for m in materials if m.get("alphaMode") == "MASK"]
    textures = data.get("textures", [])
    images = data.get("images", [])
    for image in images:
        if "uri" in image or "bufferView" not in image:
            raise ValueError("Preview images must be embedded in the GLB")
        view = data["bufferViews"][image["bufferView"]]
        if view["buffer"] != 0 or view["byteLength"] <= 0:
            raise ValueError("Invalid embedded image buffer")
    for mesh in meshes:
        for primitive in mesh.get("primitives", []):
            attributes = primitive["attributes"]
            count = data["accessors"][attributes["POSITION"]]["count"]
            vertices += count
            if "material" in primitive:
                material = materials[primitive["material"]]
                texture = material.get("pbrMetallicRoughness", {}).get("baseColorTexture")
                if texture is not None:
                    images[textures[texture["index"]]["source"]]
                    if f"TEXCOORD_{texture.get('texCoord', 0)}" not in attributes:
                        raise ValueError("Textured primitive missing UV coordinates")
                    textured_primitives += 1
            if primitive.get("mode", 4) == 4:
                triangles += data["accessors"][primitive["indices"]]["count"] // 3 if "indices" in primitive else count // 3
            if "JOINTS_0" in attributes and "WEIGHTS_0" in attributes:
                skin_primitives += 1
    skins = data.get("skins", [])
    nodes = data.get("nodes", [])
    skinned_nodes = sum("skin" in n and "mesh" in n for n in nodes)
    joint_names = [[nodes[index].get("name", "") for index in skin["joints"]] for skin in skins]
    joint_ids = {index for skin in skins for index in skin["joints"]}
    clips = []
    for animation in data.get("animations", []):
        times = []
        for channel in animation["channels"]:
            target = channel["target"]
            if target.get("node") not in joint_ids or target["path"] not in ("translation", "rotation"):
                continue
            sampler = animation["samplers"][channel["sampler"]]
            keys = data["accessors"][sampler["input"]]
            if keys["count"] != data["accessors"][sampler["output"]]["count"]:
                raise ValueError("Animation keyframe counts disagree")
            times.append(keys)
        if times:
            clips.append({"name": animation.get("name"), "samples": max(k["count"] for k in times),
                          "start": min(k["min"][0] for k in times),
                          "end": max(k["max"][0] for k in times)})
    return {"clips": clips, "bytes": length, "meshes": len(meshes), "triangles": triangles,
            "vertices": vertices, "skins": len(skins), "joints_per_skin": [len(s["joints"]) for s in skins],
            "skinned_primitives": skin_primitives, "skinned_nodes": skinned_nodes,
            "joint_names_per_skin": joint_names,
            "mesh_node_names": [n.get("name", "") for n in nodes if "mesh" in n],
            "materials": len(materials), "images": len(images), "alpha_masks": masks,
            "textured_primitives": textured_primitives, "animations": len(data.get("animations", []))}


def asset_objects(bpy, before):
    """Scope to newly imported scene objects, not the Fast64 material library.

    For skeleton imports include only meshes attached to one of the new rigs.
    This uses hierarchy/modifier relationships, not just a name convention.
    """
    new = [obj for obj in bpy.context.scene.objects if obj.name not in before]
    rigs = [obj for obj in new if obj.type == "ARMATURE"]
    rig_names = {obj.name for obj in rigs}

    def belongs_to_rig(obj):
        parent = obj.parent
        while parent is not None:
            if parent.name in rig_names:
                return True
            parent = parent.parent
        return any(mod.type == "ARMATURE" and mod.object is not None
                   and mod.object.name in rig_names for mod in obj.modifiers)

    meshes = [obj for obj in new if obj.type == "MESH"
              and not obj.name.startswith("fast64_f3d_material_library")
              and (not rigs or belongs_to_rig(obj))]
    if not meshes:
        raise RuntimeError("No mesh belongs to the imported asset")
    return rigs + meshes


def scene_metrics(bpy, objects):
    meshes = [obj for obj in objects if obj.type == "MESH"]
    armatures = [obj for obj in objects if obj.type == "ARMATURE"]
    if not meshes or not any(obj.data.polygons for obj in meshes):
        raise RuntimeError("Import produced no polygonal mesh")
    for obj in meshes:
        obj.data.calc_loop_triangles()
    return {"meshes": len(meshes), "vertices": sum(len(o.data.vertices) for o in meshes),
            "polygons": sum(len(o.data.polygons) for o in meshes),
            "triangles": sum(len(o.data.loop_triangles) for o in meshes),
            "armatures": len(armatures), "bones": sum(len(o.data.bones) for o in armatures),
            "bones_per_armature": {o.name: len(o.data.bones) for o in armatures},
            "bone_names_per_armature": {o.name: [bone.name for bone in o.data.bones] for o in armatures},
            "export_objects": [o.name for o in objects],
            "materials": sorted({m.name for o in meshes for m in o.data.materials if m}),
            "actions": len(bpy.data.actions)}


def export_glb(bpy, path: Path, objects, expected=None, *, textured=False, animated=False, library=False, variants=None):
    """Export the selected objects with either no materials or translated materials."""
    # Also clear slots explicitly: even an exporter set to NONE may inspect
    # material nodes for vertex color/UV choices. Never change the source files.
    # Explicit selection prevents hidden/library meshes from entering the GLB.
    layer = bpy.context.view_layer
    # In a background bpy process, linking objects need not synchronously
    # populate the view layer. Evaluate it before reading/selecting objects.
    layer.update()
    layer_names = {obj.name for obj in layer.objects}
    requested = {obj.name for obj in objects}
    if not requested or not requested.issubset(layer_names):
        raise RuntimeError(f"Export objects missing from view layer: {requested - layer_names}")
    for obj in layer.objects:
        obj.select_set(False)
    for obj in objects:
        obj.select_set(True)
        if obj.type == "MESH" and not textured:
            obj.data.materials.clear()
    layer.objects.active = next((o for o in objects if o.type == "ARMATURE"), objects[0])
    layer.update()
    selected = {obj.name for obj in layer.objects if obj.select_get()}
    if selected != requested:
        raise RuntimeError(f"Export selection mismatch: expected {requested}, got {selected}")
    partial = path.with_name(path.stem + ".partial.glb")
    partial.unlink(missing_ok=True)
    path.unlink(missing_ok=True)
    result = bpy.ops.export_scene.gltf(
        filepath=str(partial), export_format="GLB",
        export_materials="EXPORT" if textured else "NONE",
        export_animations=animated, export_skins=True,
        export_animation_mode="ACTIONS" if library else "ACTIVE_ACTIONS",
        export_anim_single_armature=False, export_merge_animation="ACTION", export_nla_strips_merged_animation_name="Idle",
        export_frame_range=not library, export_frame_step=1, export_force_sampling=True,
        export_optimize_animation_size=False, export_rest_position_armature=True,
        use_selection=True, export_def_bones=False,
    )
    if "FINISHED" not in result:
        raise RuntimeError(f"GLB exporter returned {result}")
    if variants is not None:
        variants.embed(partial)
    metrics = inspect_glb(partial)
    if metrics["triangles"] == 0 or (not textured and metrics["materials"]):
        raise ValueError("Unexpected geometry or material count in GLB")
    if expected:
        if metrics["triangles"] != expected["triangles"]:
            raise ValueError(f"Triangle count mismatch: {metrics['triangles']} vs {expected['triangles']}")
        if expected["armatures"] and not (
            metrics["skins"] and metrics["skinned_primitives"] and metrics["skinned_nodes"]
            and max(metrics["joints_per_skin"], default=0) > 0
        ):
            raise ValueError("Imported armature missing from exported skin")
        if expected["armatures"]:
            # Allow exporter-added synthetic joints, but every source bone must
            # occur in a skin, not merely as an unbound node in the GLB.
            glb_joint_sets = [set(names) for names in metrics["joint_names_per_skin"]]
            for armature, names in expected["bone_names_per_armature"].items():
                if not any(set(names).issubset(joints) for joints in glb_joint_sets):
                    raise ValueError(f"Not all bones of {armature} are present in an exported skin")
    partial.replace(path)
    return {"file": str(path), **metrics}


def main():
    global OUTPUT, REPORT
    parser = argparse.ArgumentParser()
    parser.add_argument("--profile", type=Path)
    parser.add_argument("--job", type=Path)
    parser.add_argument("--discover-only", action="store_true")
    parser.add_argument("--output-dir", type=Path)
    args = parser.parse_args()
    if args.output_dir is not None:
        OUTPUT = args.output_dir.resolve()
        REPORT = OUTPUT / "probe.json"
    OUTPUT.mkdir(parents=True, exist_ok=True)
    report = {"version": "0.0.7.5.3", "export_mode": "preview-materials", "stages": {}, "asset_import": "not tested"}
    for stale in ("smoke.glb", "asset.glb", "smoke.partial.glb", "asset.partial.glb"):
        (OUTPUT / stale).unlink(missing_ok=True)
    save_report(report)
    job = json.loads(args.job.read_text()) if args.job else None
    report["target"] = job
    if not record(report, "asset_inventory", lambda: asset_inventory(REPO, job["source"])
                  if job else asset_inventory(REPO)):
        return 1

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
        result = export_glb(bpy, OUTPUT / "smoke.glb", [obj], scene_metrics(bpy, [obj]))
        bpy.data.objects.remove(obj, do_unlink=True)
        bpy.data.meshes.remove(mesh)
        return result
    if not record(report, "synthetic_glb", smoke):
        return 1

    addon_name = None

    def register():
        nonlocal addon_name
        sha = run("git", "-C", FAST64, "rev-parse", "HEAD", capture_output=True, text=True).stdout.strip()
        if sha != LOCK["fast64"]["commit"]:
            raise RuntimeError(f"Fast64 commit mismatch: {sha}")
        addon = fast64.load_and_register(FAST64)
        addon_name = addon.__name__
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

    static = bool(job and job.get("display_list"))
    imported_objects = []
    variants = flipbooks.Library({})
    character = job.get("character") if job else None

    def import_asset():
        before = {obj.name for obj in bpy.context.scene.objects}
        default_eye = None
        scale_info = None
        if static:
            scale_info = fast64.import_display_list(bpy, REPO, addon_name, job)
        elif args.profile:
            fast64.import_with_profile(bpy, json.loads(args.profile.read_text()))
        else:
            overlay = job["overlay"] if job else fast64.REFERENCE_OVERLAY
            with fast64.observe_scale(addon_name, overlay) as scale_info, flipbooks.observe(addon_name, character) as names:
                variants.names = names
                if job:
                    fast64.import_skeleton(bpy, REPO, addon_name, job)
                else:
                    default_eye = fast64.import_reference_preview(bpy, REPO, addon_name)
        bpy.context.view_layer.update()
        imported_objects.extend(asset_objects(bpy, before))
        metrics = scene_metrics(bpy, imported_objects)
        metrics["default_eye"] = default_eye
        included = set(metrics["export_objects"])
        metrics["excluded_meshes_and_armatures"] = sorted({
            obj.name for obj in bpy.data.objects if obj.type in {"MESH", "ARMATURE"}
            and obj.name not in included})
        if static:
            if metrics["armatures"] or not metrics["triangles"] or metrics["meshes"] != 1:
                raise ValueError("Expected one static mesh with geometry")
        elif job and (metrics["armatures"] != 1 or not metrics["bones"] or not metrics["triangles"]):
            raise ValueError("Expected one nonempty rig with geometry")
        if not job and args.profile is None and (metrics["triangles"] != 500 or metrics["bones"] != 23):
            raise ValueError(f"Reference geometry/rig mismatch: {metrics}")
        if scale_info is not None:
            metrics["scale"] = scale_info if static else fast64.scale_metrics(imported_objects, scale_info)
        return metrics

    report["asset_import"] = "in progress"
    ok = record(report, "profile_import", import_asset)
    if ok:
        metrics = report["stages"]["profile_import"]["result"]
        print(f"[3D Assets Lab] Imported: {metrics['triangles']} triangles, {metrics['vertices']} vertices, "
              f"{metrics['bones']} bones, {len(metrics['materials'])} materials", flush=True)
        report["asset_import"] = "imported; export in progress"
        ok = record(report, "preview_materials", lambda: preview_materials.translate(
            bpy, imported_objects, addon_name, variants, character))
        if ok and static:
            ok = record(report, "idle_animation", lambda: None)
        elif ok and not args.profile:
            ok = record(report, "idle_animation", lambda: fast64.import_clips(
                bpy, REPO, addon_name, imported_objects, job) if job else fast64.import_reference_idle(
                bpy, REPO, addon_name, imported_objects))
        if ok:
            clip = report["stages"].get("idle_animation", {}).get("result") or {}
            ok = record(report, "asset_glb", lambda: export_glb(
                bpy, OUTPUT / "asset.glb", imported_objects, metrics, textured=True, animated="frames" in clip,
                library=bool(clip.get("clips")), variants=variants))
    report["asset_import"] = "preview exported; fidelity unverified" if ok else "failed"
    save_report(report)
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
