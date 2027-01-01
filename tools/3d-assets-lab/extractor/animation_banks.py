"""Explicit skeleton-to-bank associations, independent of the Objects tab."""
import re

from .library import COMMENT
from .targets import definition

# Order follows EnZl3_HobPlayAnimation. IDs in the UI are one-based.
LIBRARIES = {
    "object_zl2/gZelda2Skel": {
        "source": "src/overlays/actors/ovl_En_Zl3/z_en_zl3.c",
        "banks": [("object_zl2_anime2", "sHobZeldaAnimations"),
                  ("object_zl2_anime1", "sHobZeldaAnimations1")],
        "idle": "gZelda2Anime2Anim_009FBC",
    }
}


def table_order(repo, spec):
    path = repo / spec["source"]
    if not path.resolve().is_relative_to(repo.resolve()):
        return None
    try:
        code = COMMENT.sub("", path.read_text())
    except (OSError, UnicodeError):
        return None
    order = {}
    for package, table in spec["banks"]:
        match = re.search(r"\b" + re.escape(table) + r"\s*\[\s*\]\s*=\s*\{([^{}]*)\}", code)
        if not match:
            return None
        entries = match[1].strip().rstrip(",").split(",")
        names = [re.fullmatch(r"\s*&\s*(\w+)\s*", entry) for entry in entries]
        if not all(names):
            return None
        order[package] = [m[1] for m in names]
    return order


def attach_banks(jobs, index, repo):
    packages = {p["name"]: p for p in index["objects"]}
    for key, spec in LIBRARIES.items():
        if key not in jobs:
            continue
        job = jobs[key]
        order = table_order(repo, spec)
        warnings = []
        if not order:
            warnings.append("Animation tables unavailable. Game numbering disabled.")
        job["banks"] = [name for name, _ in spec["banks"]]
        job["bank_source"] = spec["source"]
        total = sum(map(len, order.values())) if order else None
        offset = 0
        used = {c["symbol"] for c in job["clips"]}
        for package in job["banks"]:
            items = packages.get(package, {}).get("resources", [])
            available = {item["name"]: definition(item, package) for item in items
                         if item["group"] == "Animations" and item["defined"]
                         and item["type"] in ("Animation", "AnimationHeader")}
            names = order[package] if order else sorted(available)
            if not names or not available:
                warnings.append(f"No animation definitions in {package}.")
            for number, name in enumerate(names, 1):
                if not available.get(name) or name in used:
                    if available:
                        warnings.append(f"Missing or duplicate animation: {package}/{name}")
                    continue
                used.add(name)
                entry = dict(package=package, package_index=number, package_count=len(names))
                if order:
                    entry.update(library_index=offset + number, library_count=total)
                if name == spec["idle"]:
                    entry["label"] = "Idle"
                job["clips"].append(dict(symbol=name, path=available[name], bank=entry))
            offset += len(names)
        # Import priority controls the first pose. Display order is independent.
        job["clips"].sort(key=lambda clip: clip["symbol"] != spec["idle"])
        job["bank_warnings"] = warnings
    for job in jobs.values():
        attach_actor_numbers(job, repo)


def actor_numbers(code, symbols):
    """Use literal table positions only. Repeated entries are distinct game slots."""
    code = COMMENT.sub("", code)
    tables = set()
    for match in re.finditer(r"\b(AnimationInfo\s+|AnimationHeader\s*\*\s*)(\w+)\s*"
                             r"\[[^\]]*\]\s*=\s*\{(.*?)\}\s*;", code, re.S):
        body = match[3].strip().rstrip(",")
        if match[1].startswith("AnimationInfo"):
            # Reject designated initializers, macros or conditional rows rather
            # than letting an unparsed element shift every subsequent index.
            row = r"\{\s*(?:&\s*(\w+)|NULL)\s*,[^{}#]*\}"
            if not re.fullmatch(row + r"(?:\s*,\s*" + row + r")*", body):
                continue
            names = tuple(re.findall(row, body))
        else:
            items = [re.fullmatch(r"\s*(?:&\s*(\w+)|NULL)\s*", item) for item in body.split(",")]
            if not all(items):
                continue
            names = tuple(item[1] for item in items)
        if symbols.intersection(names):
            tables.add(names)
    if len(tables) != 1:
        return {}
    result = {}
    for number, name in enumerate(tables.pop()):
        if name in symbols:
            result.setdefault(name, []).append(number)
    return result


def attach_actor_numbers(job, repo):
    overlay = job.get("overlay")
    if not overlay or not job.get("clips") or job.get("banks"):
        return
    path = repo / "src/overlays/actors" / overlay / ("z_" + overlay[4:].lower() + ".c")
    if not path.resolve().is_relative_to(repo.resolve()):
        return
    try:
        numbers = actor_numbers(path.read_text(), {clip["symbol"] for clip in job["clips"]})
    except (OSError, UnicodeError):
        return
    for clip in job["clips"]:
        if clip["symbol"] in numbers:
            clip["actor_indices"] = numbers[clip["symbol"]]
