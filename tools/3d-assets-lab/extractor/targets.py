"""Resolve preview jobs from indexed symbols only. Never accept import settings from HTTP."""
from pathlib import Path
import re

from .library import VERSION

DEFAULT_KEY = "object_zoraban_girl/gZorabanGirlSkel"
STANDARD = {"Normal / Standard", "Flex / Standard", "SkeletonHeader", "FlexSkeletonHeader"}
OVERLAYS = {
    "object_ts": "ovl_En_Takara_Man", "object_firefly": "ovl_En_Firefly",
    "object_bg": "ovl_En_Bom_Bowl_Man", "object_cow": "ovl_En_Cow",
    "object_zl2": "ovl_En_Zl2", "object_rd": "ovl_En_Rd",
    "object_goma": "ovl_Boss_Goma", "object_crow": "ovl_En_Crow",
    "object_niw": "ovl_En_Niw", "object_bird": "ovl_En_Bird",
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


def actor_defaults(repo):
    result = {}
    if not repo:
        return result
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
        for skel, anim in re.findall(
                r"\bSkelAnime_Init(?:Flex)?\s*\([^,;]+,[^,;]+,\s*&(\w+)\s*,\s*&(\w+)\s*,", code):
            result.setdefault(skel, set()).add(anim)
    return result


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
    initial = actor_defaults(repo)
    packages = {p["name"]: p for p in index["objects"]}
    jobs = {}
    for model in index["models"]:
        key, name, symbol = model["key"], model["package"], model["symbol"]
        pkg = packages[name]
        if model["kind"] != "Skeleton":
            model["blocked"] = "Static display list · metadata only"
            continue
        skeleton = next(i for i in pkg["resources"] if i["group"] == "Skeletons" and i["name"] == symbol)
        source = definition(skeleton, name)
        if skeleton["type"] not in STANDARD:
            model["blocked"] = skeleton["type"] + " · metadata only"
        elif not source or not skeleton["defined"] or not re.fullmatch(r"\w+/\w+", key):
            model["blocked"] = "Missing local skeleton definition"
        else:
            job = dict(id=key, name=model["name"], type="Skeletal model", package=name,
                       skeleton=symbol, source=Path(source).parent.as_posix(), overlay=OVERLAYS.get(name))
            job["clips"] = candidates(pkg, symbol, key, initial)
            jobs[key] = job
            model["previewable"] = True
    return jobs
