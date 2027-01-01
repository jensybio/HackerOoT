"""Resolve preview jobs from indexed symbols only. Never accept import settings from HTTP."""
from pathlib import Path
import re

from .library import VERSION
from .shared_textures import attach_textures

DEFAULT_KEY = "object_zoraban_girl/gZorabanGirlSkel"
STANDARD = {"Normal / Standard", "Flex / Standard", "SkeletonHeader", "FlexSkeletonHeader"}
OVERLAYS = {
    "object_ma1": "ovl_En_Ma1", "object_ma2": "ovl_En_Ma2",
    "object_ru1": "ovl_En_Ru1", "object_ru2": "ovl_En_Ru2",
    "object_im": "ovl_Demo_Im", "object_nb": "ovl_En_Nb", "object_zo": "ovl_En_Zo",
    "object_zl1": "ovl_En_Zl1", "object_zl4": "ovl_En_Zl4",
    "object_ts": "ovl_En_Takara_Man", "object_firefly": "ovl_En_Firefly",
    "object_bg": "ovl_En_Bom_Bowl_Man", "object_cow": "ovl_En_Cow",
    "object_zl2": "ovl_En_Zl2", "object_rd": "ovl_En_Rd",
    "object_goma": "ovl_Boss_Goma", "object_crow": "ovl_En_Crow",
    "object_niw": "ovl_En_Niw", "object_bird": "ovl_En_Bird",
}


# One root display list per complete model. Get Item scale is the
# presentation transform in Player_DrawGetItemImpl, not an actor scale.
STATIC_MODELS = {
    "object_plaque/Plaque": ("Plaque", "ovl_En_Plaque", 0.1),
    "object_ice_objects/object_ice_objects_DL_000190": ("Ice Cavern Block", "ovl_Bg_Ice_Objects", 0.1),
    "object_gi_shield_1/gGiDekuShieldDL": ("Deku Shield", None, 0.2),
    "object_gi_sword_1/gGiKokiriSwordDL": ("Kokiri Sword", None, 0.2),
    "object_gi_key/gGiSmallKeyDL": ("Small Key", None, 0.2),
}


def definition(item, package):
    roots = [Path(base) / "assets/objects" / package for base in (".", f"extracted/{VERSION}")]
    for path in item["files"]:
        file = Path(path)
        if file.suffix == ".c" and file.parent in roots:
            return file.as_posix()
    return None


# Only use known actor associations or literal skeleton/animation pairs.
DEFAULTS = {DEFAULT_KEY: "gZorabanGirlSkelObject_bg_anim_009890Anim"}
INITIAL = {"object_goma": "gGohmaIdleCrouchedAnim", "object_bg": "gChuGirlNoddingOffAnim"}


# Only infer an NPC binding when a single profile owns the object and
# the same source explicitly references the skeleton and a texture segment.
PROFILE = re.compile(
    r"\bActorProfile\s+\w+\s*=\s*\{\s*\w+\s*,\s*(\w+)\s*,[^,{}]+,\s*(OBJECT_\w+)\s*,"
)


def actor_sources(repo):
    result, owners = {}, {}
    if not repo:
        return result, owners
    repo = repo.resolve()
    actors = repo / "src/overlays/actors"
    for file in sorted(actors.glob("ovl_*/*.c")):
        if not file.resolve().is_relative_to(repo):
            continue
        try:
            code = file.read_text(errors="replace")
        except OSError:
            continue
        code = re.sub(r"/\*.*?\*/|//[^\n]*", "", code, flags=re.S)
        for category, enum in PROFILE.findall(code):
            owners.setdefault(enum, []).append((category, file.parent.name, code))
        for skel, anim in re.findall(
                r"\bSkelAnime_Init(?:Flex)?\s*\([^,;]+,[^,;]+,\s*&(\w+)\s*,\s*&(\w+)\s*,", code):
            result.setdefault(skel, set()).add(anim)
    return result, owners


def npc_overlay(owners, package, symbol):
    matches = owners.get(package.get("enum"), [])
    if len(matches) != 1:
        return None
    category, overlay, code = matches[0]
    if (category == "ACTORCAT_NPC" and re.fullmatch(r"ovl_\w+", overlay)
            and re.search(r"&\s*" + re.escape(symbol) + r"\b", code)
            and re.search(r"\bgSPSegment\s*\([^,]+,\s*0x0[89]\s*,", code)):
        return overlay
    return None


def candidates(pkg, symbol, key, initial):
    clips = []
    for item in pkg["resources"]:
        if item["group"] != "Animations" or not item["defined"] or item["type"] not in ("Animation", "AnimationHeader"):
            continue
        path = definition(item, pkg["name"])
        if path:
            clips.append(dict(path=path, symbol=item["name"]))
    matches = initial.get(symbol, set()).intersection(c["symbol"] for c in clips)
    preferred = INITIAL.get(pkg["name"]) or (next(iter(matches)) if len(matches) == 1 else None)

    def priority(clip):
        name = clip["symbol"]
        if name == DEFAULTS.get(key):
            return 0
        if name == preferred:
            return 1
        for rank, word in enumerate(("idle", "stand", "wait"), 2):
            if word in name.lower():
                return rank
        return 5
    return sorted(clips, key=priority)


def targets(index, repo=None):
    initial, owners = actor_sources(repo)
    packages = {p["name"]: p for p in index["objects"]}
    jobs = {}
    for model in index["models"]:
        key, name, symbol = model["key"], model["package"], model["symbol"]
        pkg = packages[name]
        if model["kind"] != "Skeleton":
            spec = STATIC_MODELS.get(key)
            if not spec or key != f"{name}/{symbol}" or model["kind"] != "Display list":
                model["blocked"] = "Static display list · metadata only"
                continue
            title, overlay, scale = spec
            model["name"] = title
            item = next((r for r in pkg["resources"] if r["group"] == "Display lists"
                         and r["name"] == symbol and r["defined"]), None)
            source = definition(item, name) if item else None
            if not source:
                model["blocked"] = "Missing local display list definition"
                continue
            jobs[key] = dict(id=key, name=title, type="Static model", package=name,
                             display_list=symbol, source=Path(source).parent.as_posix(),
                             overlay=overlay, scale=scale, clips=[])
            model["previewable"] = True
            continue
        skeleton = next(i for i in pkg["resources"] if i["group"] == "Skeletons" and i["name"] == symbol)
        source = definition(skeleton, name)
        if skeleton["type"] not in STANDARD:
            model["blocked"] = skeleton["type"] + " · metadata only"
        elif not source or not skeleton["defined"] or not re.fullmatch(r"\w+/\w+", key):
            model["blocked"] = "Missing local skeleton definition"
        else:
            job = dict(id=key, name=model["name"], type="Skeletal model", package=name,
                       skeleton=symbol, source=Path(source).parent.as_posix(), overlay=OVERLAYS.get(name) or npc_overlay(owners, pkg, symbol))
            job["clips"] = candidates(pkg, symbol, key, initial)
            jobs[key] = job
            model["previewable"] = True
    attach_textures(jobs, index, repo)
    index["models"].sort(key=lambda m: (m["key"] != DEFAULT_KEY, m["name"].casefold()))
    return jobs
