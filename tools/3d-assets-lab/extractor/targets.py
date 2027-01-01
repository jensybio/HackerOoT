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


def targets(index):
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
            counts = pkg["counts"]
            if counts["Skeletons"] == 1 and counts.get("Animations") == 1:
                anim = next(i for i in pkg["resources"] if i["group"] == "Animations")
                path = definition(anim, name)
                if path and anim["defined"] and anim["type"] in ("Animation", "AnimationHeader"):
                    job["clip"] = {"path": path, "symbol": anim["name"]}
            jobs[key] = job
            model["previewable"] = True
    return jobs
