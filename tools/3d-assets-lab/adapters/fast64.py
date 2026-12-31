"""Version-specific integration boundary. No Blender imports at module load."""
import importlib
import inspect
import sys
from pathlib import Path


def load_and_register(checkout: Path):
    # Fast64 uses absolute imports of fast64_internal as well as a root add-on
    # package. Put both paths on the isolated worker's module search path.
    sys.path[:0] = [str(checkout), str(checkout.parent)]
    addon = importlib.import_module(checkout.name)
    if Path(addon.__file__).resolve().parent != checkout.resolve():
        raise RuntimeError(f"Unexpected Fast64 module: {addon.__file__}")
    addon.register()
    return addon


def configure_oot(bpy, repo: Path):
    """Select OoT before touching any game-dependent RNA getters."""
    scene = bpy.context.scene
    scene.gameEditorMode = "OOT"
    scene.fast64.oot.oot_decomp_path = str(repo.resolve())
    if scene.gameEditorMode != "OOT":
        raise RuntimeError("Fast64 did not select OoT mode")
    return {"game": scene.gameEditorMode, "decomp_path": scene.ootDecompPath}


def reference_profile(repo: Path):
    """Reference fixture tested on macOS with the pinned Fast64 revision."""
    settings = "fast64.oot.skeletonImportSettings."
    return {
        "operator": "object.oot_import_skeleton",
        "scene_settings": {
            "gameEditorMode": "OOT",
            "fast64.oot.oot_decomp_path": str(repo.resolve()),
            settings + "mode": "Generic",
            settings + "name": "gZorabanGirlSkel",
            settings + "folder": "object_zoraban_girl",
            settings + "actorOverlayName": "ovl_En_Zoraban_Girl",
            settings + "isCustom": False,
            settings + "autoDetectActorScale": True,
            settings + "import_animations": False,
        },
        "arguments": {},
    }


def describe_importers(bpy):
    """Report actual registered RNA operators; do not assume API names."""
    result = []
    for namespace in dir(bpy.ops):
        module = getattr(bpy.ops, namespace)
        for name in dir(module):
            label = f"{namespace}.{name}"
            lower = label.lower()
            if "import" not in lower or not any(
                word in lower for word in ("skeleton", "animation", "displaylist", "display_list", "f3d", "oot", "z64")
            ):
                continue
            try:
                operator = getattr(module, name)
                rna = operator.get_rna_type()
                properties = [
                    {"name": p.identifier, "type": p.type}
                    for p in rna.properties if p.identifier != "rna_type"
                ]
                cls = bpy.types.Operator.bl_rna_get_subclass_py(rna.identifier)
                result.append({"operator": label, "properties": properties,
                               "poll": bool(operator.poll()), "source": inspect.getsourcefile(cls) if cls else None})
            except Exception as exc:
                result.append({"operator": label, "error": str(exc)})
    return result


def describe_scene_settings(bpy):
    """List nested Fast64 property-group names, bounded to avoid RNA cycles."""
    def walk(group, prefix, depth):
        if depth > 5:
            return []
        rows = []
        for prop in group.bl_rna.properties:
            key = prop.identifier
            if key == "rna_type":
                continue
            path = f"{prefix}.{key}"
            rows.append({"path": path, "type": prop.type})
            if prop.type == "POINTER":
                value = getattr(group, key, None)
                if isinstance(value, bpy.types.PropertyGroup):
                    rows.extend(walk(value, path, depth + 1))
        return rows
    result = []
    for prop in bpy.context.scene.bl_rna.properties:
        name = prop.identifier
        if name == "gameEditorMode" or any(tag in name.lower() for tag in ("fast64", "oot", "z64")):
            result.append({"path": name, "type": prop.type})
            if prop.type == "POINTER":
                value = getattr(bpy.context.scene, name, None)
                if isinstance(value, bpy.types.PropertyGroup):
                    result.extend(walk(value, name, 1))
    return result


def import_with_profile(bpy, profile: dict):
    """Explicit, version-specific RNA profile; never eval arbitrary code."""
    for path, value in profile.get("scene_settings", {}).items():
        parts = path.split(".")
        if not all(p.isidentifier() and not p.startswith("_") for p in parts):
            raise ValueError(f"Invalid scene path: {path}")
        group = bpy.context.scene
        for part in parts[:-1]:
            group = getattr(group, part)
        setattr(group, parts[-1], value)
    namespace, name = profile["operator"].split(".")
    if not all(p.isidentifier() and not p.startswith("_") for p in (namespace, name)):
        raise ValueError("Invalid operator")
    op = getattr(getattr(bpy.ops, namespace), name)
    if not op.poll():
        raise RuntimeError(f"Operator poll failed (UI/context dependency): {profile['operator']}")
    result = op("EXEC_DEFAULT", **profile.get("arguments", {}))
    if "FINISHED" not in result:
        raise RuntimeError(f"Import did not finish: {result}")
