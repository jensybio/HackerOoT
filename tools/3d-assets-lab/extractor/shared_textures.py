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


def external_packages(repo, job):
    path = f"assets/xml/objects/{job['package']}.xml"
    xml = checked(repo, path)
    if not xml.is_file():
        return set()
    job["object_xml"] = path
    try:
        root = ET.parse(xml)
    except ET.ParseError:
        return set()  # Package scanner already reports malformed descriptions.
    return {match[1] for node in root.iter("ExternalFile")
            if (match := re.fullmatch(r"assets/objects/(\w+)/?", node.get("OutPath", "")))}


def display_commands(repo, job, sources):
    """Read display-list includes for discovery only. Fast64 expands them during import."""
    folder = checked(repo, job["source"])
    pending = []
    for relative in sources:
        if Path(relative).parent == Path(job["source"]):
            code = COMMENT.sub("", checked(repo, relative).read_text(encoding="utf-8"))
            yield code
            pending.extend(re.findall(r"\bGfx\s+\w+\s*\[[^\]]*\]\s*=\s*\{([^}]*)\}", code))
    seen = set()
    while pending:
        for include in re.findall(r'#\s*include\s*"([^"]+\.inc\.c)"', pending.pop()):
            path = Path(include)
            if path.is_absolute() or ".." in path.parts:
                continue
            if include.startswith("assets/objects/"):
                try:
                    path = path.relative_to(Path("assets/objects") / job["package"])
                except ValueError:
                    continue
            file = folder / path
            if file in seen or not file.is_file():
                continue
            seen.add(file)
            job.setdefault("display_includes", []).append(file.relative_to(repo).as_posix())
            code = COMMENT.sub("", checked(repo, file).read_text(encoding="utf-8"))
            yield code
            pending.append(code)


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
        external = external_packages(repo, job)
        names = set()
        dimensions = set()
        for code in display_commands(repo, job, pkg["sources"]):
            names.update(re.findall(r"\b[A-Za-z_]\w*\b", code))
            for call in re.findall(r"\bgsDPLoad(?:Multi|Texture)\w*\s*\(([^;]*?)\)\s*(?=,|}|$)", code):
                dimensions.update(re.findall(r"\b\w+_(?:WIDTH|HEIGHT)\b", call))
        # A macro may be the only reference to the shared texture.
        names.update({m.rsplit("_", 1)[0] for m in names if m.endswith(("_WIDTH", "_HEIGHT"))})
        if dimensions:
            job["texture_macros"] = sorted(dimensions)
        if external:
            job["external_packages"] = sorted(external)
            for owner in sorted(external.intersection(packages)):
                if owner not in model["related"]:
                    model["related"].append(owner)

        shared = []
        for symbol in sorted(names.intersection(owners)):
            candidates = owners[symbol]
            if pkg["name"] in candidates:
                continue
            declared = external.intersection(candidates)
            if declared:
                candidates = {owner: candidates[owner] for owner in declared}
            if len(candidates) != 1:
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
    required = set(job.get("texture_macros", []))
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
            if macro not in required and not re.search(rf"\b{macro}\b", local):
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
                raise ValueError(f"{job['display_list']}: missing shared texture dimension "
                                 f"{texture['package']}/{macro}. Check extracted headers and XML, then rescan.")
            additions.append(f"#define {macro} {value}")
    result = "\n".join(additions + [local])
    missing = [m for m in sorted(required)
               if not re.search(rf"#\s*define\s+{m}\s+(?:0[xX][\da-fA-F]+|\d+)\b", result)]
    if missing:
        owners = ", ".join(job.get("external_packages", [])) or "none declared"
        raise ValueError(f"{job['display_list']}: unresolved texture dimensions: {', '.join(missing)}. "
                         f"XML external packages: {owners}. Check extracted C, headers and XML, then rescan.")
    return result
