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


# Shared packages contain unrelated skeletons. Bind exact models to their
# actor's animation table, or to the specific En_Viewer role that uses them.
SHARED_ACTORS = {
    "object_km1/gKm1Skel": "En_Ko",
    "object_kw1/gKw1Skel": "En_Ko",
    "object_ane/gCuccoLadySkel": "En_Niw_Lady",
    "object_zl4/gChildZeldaSkel": "En_Viewer",
    "object_im/gImpaSkel": "En_Viewer",
    **{f"object_{package}/gHylian{body}Skel": "En_Hy" for package, body in (
        ("aob", "Woman1"), ("bob", "Woman2"), ("cob", "Woman3"),
        ("ahg", "Man1"), ("boj", "Man2"), ("bji", "OldMan"),
        ("bba", "OldWoman"), ("cne", "YoungWoman"))},
}
OPENING_ROLES = {
    "object_zl4/gChildZeldaSkel": ("000450", "001410", "00504C", "00420C", "0048FC"),
    "object_im/gImpaSkel": ("0029CC", "002574"),
}


def shared_symbols(key, actor, code):
    code = COMMENT.sub("", code)
    if actor == "En_Viewer":
        refs = set(re.findall(r"&(object_opening_demo1_Anim_\w+)\b", code))
        return {name: [] for suffix in OPENING_ROLES[key]
                if (name := "object_opening_demo1_Anim_" + suffix) in refs}
    if actor == "En_Niw_Lady":
        return dict.fromkeys(re.findall(r"&\s*(gObjOsAnim_\w+)\b", code))
    # Preserve repeated game slots while converting each action only once.
    table = re.search(r"\bAnimationInfo\s+sAnimationInfo\s*\[.*?\]\s*=\s*\{.*?\}\s*;", code, re.S)
    if not table:
        return {}
    return actor_numbers(table[0], set(re.findall(r"&\s*(\w+)", table[0])))


def attach_shared(job, key, actor, packages, repo):
    package = "object_opening_demo1" if actor == "En_Viewer" else "object_os_anime"
    source = f"src/overlays/actors/ovl_{actor}/z_{actor.lower()}.c"
    job.update(banks=[package], bank_source=source, bank_warnings=[])
    warnings = job["bank_warnings"]
    path = repo / source
    try:
        if not path.resolve().is_relative_to(repo.resolve()):
            raise ValueError("outside checkout")
        slots = shared_symbols(key, actor, path.read_text())
    except (ValueError, OSError):
        slots = {}
    if not slots:
        warnings.append(f"No verified animation references in {actor}.")
        return
    resources = packages.get(package, {}).get("resources", [])
    items = sorted((i for i in resources if i["group"] == "Animations"
                    and i["type"] in ("Animation", "AnimationHeader")), key=lambda i: i["name"])
    if not items:
        warnings.append(f"No animation definitions in {package}.")
        return
    lookup = {item["name"]: (number, item) for number, item in enumerate(items, 1)}
    used = {clip["symbol"] for clip in job["clips"]}
    for name in sorted(slots, key=lambda symbol: symbol != "gKokiriIdleAnim"):
        if name in used:
            continue
        number, item = lookup.get(name, (None, None))
        file = definition(item, package) if item and item["defined"] else None
        if not file:
            warnings.append(f"Missing animation: {package}/{name}")
            continue
        clip = dict(symbol=name, path=file, bank=dict(package=package, package_index=number,
                                                     package_count=len(items)))
        if slots[name]:
            clip["actor_indices"] = slots[name]
        job["clips"].append(clip)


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
    # Resolve local slot numbers first, particularly Child Zelda's expressions.
    for model in index["models"]:
        key = model["key"]
        if key in jobs and key in SHARED_ACTORS:
            job = jobs[key]
            attach_shared(job, key, SHARED_ACTORS[key], packages, repo)
            model["related"] = list(dict.fromkeys([*model["related"], *job["banks"]]))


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
