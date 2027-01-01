"""Resolve direct texture references in indexed static object packages."""
from collections import defaultdict
from pathlib import Path
import re
from xml.etree import ElementTree as ET

from .source import COMMENT


def checked(repo, relative):
    path = repo / relative
    if not path.resolve().is_relative_to(repo.resolve()):
        raise ValueError(f"Texture dependency outside checkout: {relative}")
    return path


def attach_textures(jobs, index, repo):
    """Use exact identifiers, preferring local definitions. Never guess between owners."""
    if not repo:
        return
    owners = defaultdict(dict)
    packages = {p["name"]: p for p in index["objects"]}
    for pkg in packages.values():
        for item in pkg["resources"]:
            if item["group"] == "Textures" and item["defined"]:
                owners[item["name"]][pkg["name"]] = item

    for model in index["models"]:
        job = jobs.get(model["key"])
        if not job or not job.get("display_list"):
            continue
        pkg = packages[job["package"]]
        names = set()
        for relative in pkg["sources"]:
            if Path(relative).parent != Path(job["source"]):
                continue
            code = COMMENT.sub("", checked(repo, relative).read_text(encoding="utf-8"))
            for token in re.findall(r"\b[A-Za-z_]\w*\b", code):
                names.add(re.sub(r"_(WIDTH|HEIGHT)$", "", token))

        shared = []
        for symbol in sorted(names.intersection(owners)):
            candidates = owners[symbol]
            if pkg["name"] in candidates or len(candidates) != 1:
                continue
            owner, item = next(iter(candidates.items()))
            files = [f for f in item["files"] if f.endswith((".c", ".h", ".xml"))]
            # Macro-only headers may have no declaration in the symbol index.
            files.extend(f for f in packages[owner]["sources"] if f.endswith(".h"))
            files.extend(f for f in packages[owner]["images"] if Path(f).name.startswith(symbol + "."))
            shared.append(dict(symbol=symbol, package=owner, files=sorted(set(files))))
            if owner not in model["related"]:
                model["related"].append(owner)
        if shared:
            job["shared_textures"] = shared


def texture_data(repo, job, local):
    """Supply Fast64 only the texture arrays and dimensions it is missing."""
    sources = {}
    additions = []
    for texture in job.get("shared_textures", []):
        name = texture["symbol"]
        parts = []
        xml = None
        for relative in texture["files"]:
            if relative.endswith(".xml"):
                xml = relative
            elif relative.endswith((".c", ".h")):
                if relative not in sources:
                    sources[relative] = COMMENT.sub("", checked(repo, relative).read_text(encoding="utf-8"))
                parts.append(sources[relative])
        data = "\n".join(parts)
        array = re.compile(rf"\b\w+\s+{re.escape(name)}\s*\[[^\]]*\]\s*=\s*\{{[^}}]*\}}\s*;")
        if not array.search(local):
            match = array.search(data)
            if not match:
                raise ValueError(f"Missing shared texture array: {texture['package']}/{name}")
            additions.append(match.group())
        for axis in ("Width", "Height"):
            macro = name + "_" + axis.upper()
            if not re.search(rf"\b{macro}\b", local):
                continue
            pattern = rf"(?m)^[ \t]*#\s*define\s+{macro}\s+"
            if re.search(pattern + r"[0-9]", local):
                continue
            match = re.search(pattern + r"\(?\s*(0[xX][\da-fA-F]+|\d+)\s*\)?[ \t]*$", data)
            value = match.group(1) if match else None
            if not value and xml:
                root = ET.parse(checked(repo, xml))
                value = next((t.get(axis) for t in root.iter("Texture") if t.get("Name") == name), None)
            if not value or not re.fullmatch(r"0[xX][\da-fA-F]+|\d+", value):
                raise ValueError(f"Missing shared texture dimension: {texture['package']}/{macro}")
            additions.append(f"#define {macro} {value}")
    return "\n".join(additions + [local])
