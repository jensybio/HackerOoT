"""Read the two shared NPC families from their actor tables. Preview only."""
import re

from extractor.animation_banks import SHARED_ACTORS


def table(source, name):
    match = re.search(r"\b" + name + r"\s*\[[^\]]*\]\s*=\s*\{(.*?)\};", source, re.S)
    return match[1] if match else ""


def presets(source, family):
    hy = family == "Hy"
    heads = {}
    body = {"KO_BOY": "object_km1", "KO_GIRL": "object_kw1"}
    for token, package in re.findall(r"/\*\s*(ENHY_SKEL_\w+)\s*\*/\s*\{\s*(OBJECT_\w+)",
                                     table(source, "sSkeletonInfo")):
        body[token] = package.lower()
    rows = re.findall(r"(?:/\*\s*(ENHY_HEAD_\w+)\s*\*/\s*)?\{\s*(OBJECT_\w+),\s*(\w+),\s*(\w+)\s*\}",
                      table(source, "sHeadInfo" if hy else "sHead"))
    for i, (token, package, dl, array) in enumerate(rows):
        if not hy:
            token = ("KO_BOY", "KO_GIRL", "KO_FADO")[i] if i < 3 else ""
        eyes = re.findall(r"\b\w+Tex\b", table(source, array)) if array != "NULL" else []
        heads[token] = dict(package=package.lower(), dl=dl, eyes=eyes,
                            label=token.removeprefix("ENHY_HEAD_").removeprefix("KO_").replace("_", " ").title())
    items = []
    for name, head, upper, top, lower, bottom in re.findall(
            r"/\*\s*EN(?:HY|KO)_TYPE_(\w+)\s*\*/\s*\{\s*(\w+),\s*(\w+),\s*\{([^}]+)\},\s*(\w+),\s*\{([^}]+)\}",
            table(source, "sModelInfo")):
        if head not in heads or upper not in body or lower != upper:
            continue
        colors = []
        for raw in (top, bottom):
            rgb = re.findall(r"\d+", raw)
            if len(rgb) != 4 or any(int(v) > 255 for v in rgb):
                break
            colors.append("#" + "".join(f"{int(v):02x}" for v in rgb[:3]))
        if len(colors) != 2:
            continue
        if "YOUNG_WOMAN" in name:
            colors.append(colors[0] if "BROWN" in name else "#ffffff")
        items.append(dict(label=name.replace("_", " ").title(), head=heads[head],
                          body=body[upper], colors=colors))
    return items


def attach_characters(jobs, repo):
    """Only register known body/head pairs. Never accept client paths or symbols."""
    for family in ("Hy", "Ko"):
        overlay = "ovl_En_" + family
        path = repo / "src/overlays/actors" / overlay / ("z_en_" + family.lower() + ".c")
        if not path.is_file() or not path.resolve().is_relative_to(repo.resolve()):
            continue
        rows = presets(path.read_text(), family)
        packages = {r["body"] for r in rows}
        bodies = {v["package"]: k for k, v in jobs.items() if v.get("skeleton") and
                  v["package"] in packages and SHARED_ACTORS.get(k) == "En_" + family}
        rows = [r for r in rows if r["body"] in bodies]
        for r in rows:
            r["key"] = bodies[r["body"]]
        for package, key in bodies.items():
            base = jobs[key]
            default = next(r["head"] for r in rows if r["body"] == package)
            for head in {r["head"]["dl"]: r["head"] for r in rows}.values():
                variant = key if head == default else key + "@" + head["dl"]
                jobs[variant] = dict(base, overlay=overlay, character=dict(
                    family=family, head=head, presets=rows))
