"""Version-specific integration boundary. No Blender imports at module load."""
import importlib
import inspect
import math
from contextlib import contextmanager
import sys
from pathlib import Path

from extractor.shared_textures import texture_data


# Actor_Init in z_actor.c sets 0.01 before the actor-specific initializer.
# Fast64 divides by the reciprocal factor (in addition to Blender units).
DEFAULT_ACTOR_SCALE = 0.01
DEFAULT_IMPORT_FACTOR = 1.0 / DEFAULT_ACTOR_SCALE
REFERENCE_OVERLAY = "ovl_En_Zoraban_Girl"


@contextmanager
def observe_scale(addon_name, overlay):
    """Observe the pinned importer's actual lookup, including a None fallback."""
    from unittest.mock import patch

    importer = importlib.import_module(f"{addon_name}.fast64_internal.z64.skeleton.importer.functions")
    lookup = importer.ootReadActorScale
    info = {"overlay": None, "source": "Engine default (assumed, no overlay)"}
    if overlay:
        info["source"] = "Engine default (assumed, no lookup)"

    def read(base, name, link):
        result = lookup(base, name, link)
        info.update(overlay=name, source="Fast64 auto-detect" if result is not None
                    else "Engine default (no scale detected)")
        return result

    with patch.object(importer, "ootReadActorScale", read):
        yield info


def scale_metrics(objects, info):
    rig, = (obj for obj in objects if obj.type == "ARMATURE")
    factor = float(rig.ootActorScale)
    if not math.isfinite(factor) or factor <= 0:
        raise ValueError(f"Invalid Fast64 import factor: {factor}")
    if info["source"] != "Fast64 auto-detect" and not math.isclose(factor, DEFAULT_IMPORT_FACTOR, rel_tol=1e-5):
        raise ValueError(f"Unexpected fallback import factor: {factor}")
    return {**info, "actor_scale": 1 / factor, "import_factor": factor}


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
    scene.fast64.oot.oot_version = "ntsc-1.0"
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
            settings + "actorOverlayName": REFERENCE_OVERLAY,
            settings + "actorScale": DEFAULT_IMPORT_FACTOR,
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


def import_reference_preview(bpy, repo, addon_name):
    """Keep the segment for Fast64, falling back to the first image for partial sources."""
    import re
    from unittest.mock import patch

    profile = reference_profile(repo)
    actor = repo / "src/overlays/actors/ovl_En_Zoraban_Girl/z_en_zoraban_girl.c"
    source = actor.read_text() if actor.is_file() else ""
    table = re.search(r"\bsEyeTextures\s*\[\s*\]\s*=\s*\{\s*(\w+)\s*,", source)
    segment = re.search(
        r"gSPSegment\s*\(\s*POLY_OPA_DISP\+\+\s*,\s*0x08\s*,\s*"
        r"SEGMENTED_TO_VIRTUAL\(sEyeTextures\[this->eyeIndex\]\)", source
    )
    if not (table and segment and re.search(r"\bthis->eyeIndex\s*=\s*0\s*;", source)):
        import_with_profile(bpy, profile)
        return None

    module = importlib.import_module(f"{addon_name}.fast64_internal.z64.skeleton.importer.functions")
    read_model = module.getImportData
    symbol = table[1]
    array = re.search(r"\bsEyeTextures\s*\[\s*\]\s*=\s*\{([^}]*)\}", source)
    symbols = re.findall(r"\b\w+\b", array[1]) if array else []
    used = False

    def initial_eye_input(paths):
        nonlocal used
        data = read_model(paths)
        if not re.search(r"\b" + re.escape(symbol) + r"\s*\[[^\]]*\]\s*=\s*\{", data):
            return data
        if len(symbols) > 1 and all(re.search(r"\b" + re.escape(name) + r"\s*\[[^\]]*\]\s*=\s*\{", data)
                                    for name in symbols):
            used = True
            return data
        data, count = re.subn(
            r"(gsDPSetTextureImage\s*\([^,]+,[^,]+,[^,]+,\s*)0x08000000(?=\s*\))",
            lambda match: match[1] + symbol, data, flags=re.IGNORECASE
        )
        used = used or bool(count)
        return data

    with patch.object(module, "getImportData", initial_eye_input):
        import_with_profile(bpy, profile)
    return symbol if used else None


def import_reference_idle(bpy, repo, addon_name, objects):
    """Import the actor's standard non-Link action from its dedicated C file."""
    importer = importlib.import_module(f"{addon_name}.fast64_internal.z64.animation.importer.functions")
    utility = importlib.import_module(f"{addon_name}.fast64_internal.z64.utility")
    path = repo / "assets/objects/object_zoraban_girl/zoraban_girl_idle.c"
    symbol = "gZorabanGirlSkelObject_bg_anim_009890Anim"
    rig, = (obj for obj in objects if obj.type == "ARMATURE")
    scale = utility.getOOTScale(rig.ootActorScale)
    # The reference's frame data and joint indices are inline in this file.
    importer.ootImportNonLinkAnimationC(rig, str(path), symbol, scale, True)
    action = rig.animation_data.action
    if not action or tuple(action.frame_range) != (0, 30):
        raise ValueError(f"Expected 31 keys per channel starting at frame zero for {symbol}")
    action.name = "Idle"
    scene = bpy.context.scene
    scene.render.fps = 30
    scene.render.fps_base = 1.0
    scene.frame_start = 0
    scene.frame_end = 30
    scene.frame_set(0)
    # NTSC En_Zoraban_Girl advances one sample per gameplay update.
    return {"name": "Idle", "symbol": symbol, "frames": 31,
            "fps": scene.render.fps, "playback_fps": 20}


def import_display_list(bpy, repo, addon_name, job):
    """Use Fast64's OOT_ImportDL parser with an indexed source and explicit scale."""
    dl = importlib.import_module(f"{addon_name}.fast64_internal.z64.f3d.operators")
    scene = bpy.context.scene
    oot = scene.fast64.oot
    settings = oot.DLImportSettings
    folder = repo / job["source"]
    symbol = job["display_list"]
    paths = [str(p) for p in sorted(folder.glob("*.[ch]")) if not p.name.endswith(".inc.c")]
    data = dl.getImportData(paths)
    context = dl.OOTF3DContext(dl.get_F3D_GBI(), [symbol], str(repo), context="dl")
    context.ignore_tlut = "{\n#include" in data
    roots = [str(repo), str(repo / oot.get_extracted_path())]
    data = dl.ootGetIncludedAssetData(roots, paths, data) + data
    data = texture_data(repo, job, data)
    factor = 1.0 / job["scale"]
    obj = dl.importMeshC(data, symbol, dl.getOOTScale(factor), settings.removeDoubles,
                         settings.importNormals, settings.drawLayer, context)
    obj.ootActorScale = factor
    return {"overlay": job["overlay"], "actor_scale": job["scale"], "import_factor": factor,
            "source": "Actor preset" if job["overlay"] else "Get Item preset · Player_DrawGetItemImpl"}


def import_skeleton(bpy, repo, addon_name, job):
    """Use Fast64's normal decomp path resolution, including extracted assets."""
    from types import SimpleNamespace
    importer = importlib.import_module(f"{addon_name}.fast64_internal.z64.skeleton.importer.functions")
    defaults = bpy.context.scene.fast64.oot.skeletonImportSettings
    overlay = job["overlay"]
    if overlay and not (repo / "src/overlays/actors" / overlay).is_dir():
        overlay = None
    # None explicitly disables Fast64's actor lookup. RNA strings alone
    # cannot express this, so pass settings to the importer's Python API.
    settings = SimpleNamespace(
        mode="Generic", isCustom=False, customPath="", folder=job["package"], name=job["skeleton"],
        actorOverlayName=overlay, autoDetectActorScale=bool(overlay), actorScale=DEFAULT_IMPORT_FACTOR,
        flipbookUses2DArray=False, import_animations=False, applyRestPose=False,
        removeDoubles=defaults.removeDoubles, importNormals=defaults.importNormals, drawLayer=defaults.drawLayer)
    with character_import(importer, job.get("character"), job["package"]):
        importer.ootImportSkeletonC(str(repo), settings)


def check_clip(data, bones):
    values, joints, threshold, frames = data
    # One translation triplet followed by one rotation triplet per limb.
    if len(joints) != bones + 1 or not 1 <= frames <= 32767 or not 0 <= threshold <= len(values):
        raise ValueError(f"Incompatible clip: {len(joints)} triplets for {bones} bones, {frames} frames")
    for triplet in joints:
        if len(triplet) != 3 or any(index < 0 or index + (1 if index < threshold else frames) > len(values)
                                   for index in triplet):
            raise ValueError("Animation channel outside frame data")
    return frames


@contextmanager
def validated_clip(importer, job, symbol, bones, data):
    """Match the engine's read length for the two known padded Impa tables."""
    values, joints, threshold, frames = data
    expected = {"gImpaStartWhistlingAnim": 40, "gImpaWhistlingAnim": 55}
    if (job["package"] == "object_im" and job["skeleton"] == "gImpaSkel"
            and bones == 16 and len(joints) == 19 and expected.get(symbol) == frames):
        # SkelAnime_InitFlex counts limbs + root translation. Fast64 re-reads
        # and walks the whole table, so scope the same slice to this import.
        from unittest.mock import patch
        data = values, joints[:bones + 1], threshold, frames
        check_clip(data, bones)
        with patch.object(importer, "ootGetAnimationData", return_value=data):
            yield frames
    else:
        yield check_clip(data, bones)


def import_clips(bpy, repo, addon_name, objects, job):
    """Keep only validated Fast64 actions, in preferred pose order."""
    if not job["clips"]:
        return None
    rig, = (obj for obj in objects if obj.type == "ARMATURE")
    importer = importlib.import_module(f"{addon_name}.fast64_internal.z64.animation.importer.functions")
    utility = importlib.import_module(f"{addon_name}.fast64_internal.z64.utility")
    accepted, skipped = [], []
    scene = bpy.context.scene
    scene.render.fps, scene.render.fps_base = 30, 1.0
    scene.frame_start = 0
    for clip in job["clips"]:
        path, symbol = str(repo / clip["path"]), clip["symbol"]
        print(f"[3D Assets Lab] Checking {symbol}", flush=True)
        before = list(rig.animation_data.nla_tracks) if rig.animation_data else []
        try:
            data = importer.ootGetAnimationData(path, importer.getImportData([path]), symbol, False)
            with validated_clip(importer, job, symbol, len(rig.data.bones), data) as frames:
                importer.ootImportNonLinkAnimationC(
                    rig, path, symbol, utility.getOOTScale(rig.ootActorScale), False)
            action = rig.animation_data.action
            if not action or tuple(action.frame_range) != (0, frames - 1):
                raise ValueError("Unexpected action frame range")
            action.name = symbol
            track, = (t for t in rig.animation_data.nla_tracks if t not in before)
            if track.strips[0].action != action:
                raise ValueError("Missing stashed Fast64 action")
            # Fast64 stashes the action before creating the first fcurve.
            # Bind the populated slot explicitly on Blender 4.5.
            strip = track.strips[0]
            if not strip.action_slot:
                strip.action_slot = action.slots[0]
            track.mute = True
            accepted.append(dict(symbol=symbol, name=action.name, frames=frames))
            if "actor_indices" in clip:
                accepted[-1]["actor_indices"] = clip["actor_indices"]
        except Exception as exc:
            skipped.append(f"Skipped {symbol}: {exc}")
            if rig.animation_data:
                tracks = rig.animation_data.nla_tracks
                for added in [t for t in tracks if t not in before]:
                    tracks.remove(added)
        finally:
            # ACTIONS collects each single-strip track. An active action as
            # well would duplicate the last clip in Blender 4.5.
            if rig.animation_data:
                rig.animation_data.action = None
    warning = "\n".join(skipped)
    if not accepted:
        rig.animation_data_clear()
        return {"warning": warning}
    scene.frame_end = max(c["frames"] for c in accepted) - 1
    scene.frame_set(0)
    return {**accepted[0], "clips": accepted, "fps": 30, "playback_fps": 20, "warning": warning}


@contextmanager
def character_import(importer, character, package):
    """Match the actor's head override and track the last environment DL."""
    if not character:
        yield
        return
    from unittest.mock import patch
    head = character["head"]
    read = importer.getImportData
    limbs = importer.ootGetLimbs
    limb = importer.ootGetLimb
    process = importer.OOTF3DContext.processDLName
    head_name = None

    def sources(paths):
        if package != head["package"]:
            paths = [*paths, importer.ootGetObjectPath(False, "", head["package"], True),
                     importer.ootGetObjectHeaderPath(False, "", head["package"], True)]
        return read(paths)

    def capture(*args):
        nonlocal head_name
        result = limbs(*args)
        # EnKo and EnHy both override limb 15 (game IDs start at one).
        head_name = result.limb_list[14]
        return result

    def override(data, name, strict):
        result = limb(data, name, strict)
        if name == head_name:
            result.dl_name = head["dl"]
        return result

    def segment(context, name):
        result = process(context, name)
        try:
            number = int(name, 0) >> 24
        except (ValueError, TypeError):
            return result
        if number in (8, 9, 10):
            # Fast64 normally accumulates calls across limbs. These actors'
            # segments each replace the previous environment color.
            for layer in (context.materialContext.ootMaterial.opaque, context.materialContext.ootMaterial.transparent):
                for i in (8, 9, 10):
                    setattr(layer, f"segment{i:X}", i == number)
            context.materialChanged = True
        return result

    with (patch.object(importer, "getImportData", sources),
          patch.object(importer, "ootGetLimbs", capture),
          patch.object(importer, "ootGetLimb", override),
          patch.object(importer.OOTF3DContext, "processDLName", segment)):
        yield
