"""Read-only, version-specific object discovery. No Blender or ROM required."""
from collections import Counter
import re
from xml.etree import ElementTree as ET

from .source import COMMENT, DECLARATION

VERSION = "ntsc-1.0"
TABLE = "include/tables/object_table.h"
ENTRY = re.compile(r"/\*\s*(0x[\da-fA-F]+)\s*\*/\s*DEFINE_OBJECT\(\s*(\w+)\s*,\s*(\w+)\s*\)")
KINDS = {
    "Skeleton": "Skeletons", "SkeletonHeader": "Skeletons", "FlexSkeletonHeader": "Skeletons",
    "SkelCurveLimbList": "Skeletons", "Animation": "Animations", "AnimationHeader": "Animations",
    "PlayerAnimation": "Animations", "LinkAnimationHeader": "Animations", "CurveAnimation": "Animations",
    "DList": "Display lists", "Gfx": "Display lists", "Texture": "Textures", "Collision": "Collision",
}
TEX = re.compile(r"(?:tex(?:ture)?\d*|_(?:ci[48]|rgba(?:16|32)|ia[48]|ia16|i[48]))$", re.I)
NAMES = {
    "object_zoraban_girl": "Zoraban Girl", "object_ts": "Treasure Chest Game Man",
    "object_bg": "Bombchu Bowling Girl", "object_zl2": "Adult Zelda",
    "object_link_boy": "Adult Link", "object_link_child": "Young Link",
    "object_goma": "Gohma", "object_firefly": "Keese", "object_plaque": "Plaque",
    "object_gi_heart": "Recovery Heart", "object_kingdodongo": "King Dodongo",
    "object_zo": "Zora", "object_cow": "Cow", "object_box": "Treasure Chest",
}
# Curated skeletons only. Actor categories include effects, and packages
# such as object_fish also contain non-character models.
NPC_BODIES = frozenset("""
    zoraban_girl ma1 ma2 ru1 ru2 nb im ts bg zl1 zl2 zl4 zo cow dog
    horse horse_normal horse_zelda horse_ganon horse_link_child hni niw
    sa md km1 kw1 du rl kz xc ta in tk ane gr sd hs daiku toryo cs ani
    ahg boj bji bba aob bob cob cne mu oF1d_map ge1 gla geldb tr dy_obj
    ms js os ossan ds ds2 rs mk mm fu ps ka ssh owl fr dns skj shopnuts
""".split())
NPC_NAMES = {
    "km1": "Kokiri Boy", "kw1": "Kokiri Girl", "sd": "Hylian Guard",
    "rl": "Rauru", "kz": "King Zora", "tk": "Dampé", "ane": "Cucco Lady",
    "ma1": "Child Malon", "ma2": "Adult Malon", "ru1": "Child Ruto",
    "zl1": "Child Zelda (ZL1)", "zl4": "Child Zelda (ZL4)",
    "daiku": "Carpenter", "toryo": "Carpenter Boss", "hs": "Carpenter's Son",
    "gr": "Cucco Girl", "ka": "Scarecrow", "mk": "Lakeside Professor",
    "ds2": "Potion Shopkeeper", "ossan": "Shopkeeper / Shooting Gallery Man",
    "ssh": "Cursed Skulltula Family", "fr": "Frog", "dns": "Forest Stage Leader",
    "aob": "Hylian Woman 1", "bob": "Hylian Woman 2", "cob": "Hylian Woman 3",
    "ahg": "Hylian Man 1", "boj": "Hylian Man 2", "hni": "Ingo's Horse",
}
NPC_MODELS = {
    ("object_fish", "gFishingOwnerSkel"): "Fishing Pond Owner",
    ("object_mu", "object_mu_Skel_004F70"): "Haggling Townspeople",
}
RELATED = {
    "object_zl2": ["object_zl2_anime1", "object_zl2_anime2"],
    "object_link_boy": ["gameplay_keep"], "object_link_child": ["gameplay_keep"],
}
CATEGORIES = {
    "Playable Characters": "link_boy link_child",
    "Enemies": "firefly rd okuta crow dodongo dodojr st dekubaba dekunuts tp yukabyun",
    "Bosses": "goma kingdodongo ganon ganon2 fd va bxa morpha",
    "Interactive Objects": "plaque box ice_objects bdoor haka_door timeblock kibako",
}


def category(name, symbol=None, *, skeleton=True):
    key = name.removeprefix("object_")
    if skeleton and ((name, symbol) in NPC_MODELS or key in NPC_BODIES):
        return "NPCs"
    for group, keys in CATEGORIES.items():
        if key in keys.split():
            return group
    if key.startswith("gi_"):
        return "Items & Equipment"
    if key.startswith("spot") or key.endswith("_objects"):
        return "Environment"
    return "Other"


def label(symbol):
    words = re.sub(r"^g(?=[A-Z])|(?:Skeleton|Skel|DL)$", "", symbol)
    return re.sub(r"(?<=[a-z])(?=[A-Z])", " ", words.replace("_", " ")).strip() or symbol


def scan_package(repo, name, registration, folders):
    resources = {}
    issues, sources, images = [], [], []
    definitions, called = set(), set()

    def add(kind, symbol, path, detail=""):
        group = KINDS[kind]
        item = resources.setdefault((group, symbol), {"group": group, "name": symbol,
                                    "type": detail or kind, "files": []})
        if path not in item["files"]:
            item["files"].append(path)

    def read(path):
        if not path.resolve().is_relative_to(repo):
            raise ValueError("outside checkout")
        return path.read_text(encoding="utf-8")

    xml = repo / "assets/xml/objects" / (name + ".xml")
    if xml.is_file():
        try:
            root = ET.fromstring(read(xml))
            for node in root.iter():
                if node.tag in KINDS and node.get("Name"):
                    detail = " / ".join(node.get(k) for k in ("Type", "LimbType", "Format") if node.get(k))
                    add(node.tag, node.get("Name"), xml.relative_to(repo).as_posix(), detail)
        except (ET.ParseError, OSError, ValueError) as exc:
            issues.append(f"{xml.name}: {exc}")

    for folder in folders:
        if not folder.is_dir():
            continue
        if not folder.resolve().is_relative_to(repo):
            issues.append(f"{folder.name}: outside checkout")
            continue
        for path in sorted(folder.rglob("*")):
            if not path.is_file() or path.name.endswith(".inc.c"):
                continue
            relative = path.relative_to(repo).as_posix()
            if path.suffix.lower() == ".png":
                images.append(relative)
                continue
            if path.suffix not in (".c", ".h"):
                continue
            try:
                source = COMMENT.sub("", read(path))
            except (OSError, ValueError) as exc:
                issues.append(f"{relative}: {exc}")
                continue
            sources.append(relative)
            called.update(re.findall(r"\bgsSP(?:DisplayList|BranchList)\(\s*(\w+)", source))
            for match in DECLARATION.finditer(source):
                kind, symbol, _ = match.groups()
                if kind in ("u64", "u32", "u16", "u8") and TEX.search(symbol):
                    kind = "Texture"
                if kind in KINDS:
                    add(kind, symbol, relative)
                    if source[match.end()] == "=":
                        definitions.add(symbol)

    items = sorted(resources.values(), key=lambda item: (item["group"], item["name"]))
    for item in items:
        item["defined"] = item["name"] in definitions
    uid, enum = registration or (None, None)
    package = dict(name=name, id=uid, enum=enum, sources=sources, images=images,
                   xml=xml.is_file(), issues=issues, resources=items,
                   counts=dict(Counter(item["group"] for item in items)))
    # Keep individual limb/material display lists in Objects. Standalone
    # display lists are candidates, not a claim that the renderer supports them.
    candidates = [i for i in items if i["group"] == "Skeletons"]
    if not candidates:
        candidates = [i for i in items if i["group"] == "Display lists"
                      and i["name"] not in called and not i["name"].startswith(("mat_", "mat_revert_"))
                      and not re.search(r"_tri_\d+$", i["name"])]
    models = []
    for item in candidates:
        symbol = item["name"]
        title = NAMES.get(name, label(symbol)) if len(candidates) == 1 else label(symbol)
        skeleton = item["group"] == "Skeletons"
        original = title
        if skeleton:
            title = NPC_MODELS.get((name, symbol))
            if not title:
                title = NPC_NAMES.get(name.removeprefix("object_"), original) if len(candidates) == 1 else original
        models.append(dict(key=f"{name}/{symbol}", name=title, package=name, symbol=symbol,
                           category=category(name, symbol, skeleton=skeleton),
                           related=[name, *RELATED.get(name, [])],
                           kind="Skeleton" if skeleton else "Display list"))
        if title != original:
            models[-1]["alias"] = original
    return package, models


def discover(repo):
    repo = repo.resolve()
    table = repo / TABLE
    warnings = []
    registrations = {}
    try:
        if not table.resolve().is_relative_to(repo):
            raise ValueError("outside checkout")
        registrations = {name: (uid, enum) for uid, name, enum in ENTRY.findall(table.read_text())}
        if not registrations:
            warnings.append("No registered packages found in object_table.h")
    except (OSError, ValueError) as exc:
        warnings.append(f"{TABLE}: {exc}")
    roots = [repo / "assets/objects", repo / "extracted" / VERSION / "assets/objects"]
    if not roots[1].is_dir():
        warnings.append(f"Missing extracted/{VERSION}/assets/objects")
    names = set(registrations)
    for root in roots:
        if root.is_dir() and root.resolve().is_relative_to(repo):
            names.update(p.name for p in root.iterdir() if p.is_dir() and re.fullmatch(r"\w+", p.name))
    objects, models = [], []
    for name in sorted(names):
        package, candidates = scan_package(repo, name, registrations.get(name), [r/name for r in roots])
        objects.append(package)
        models.extend(candidates)
    models.sort(key=lambda m: (m["package"] != "object_zoraban_girl", m["name"].casefold()))
    summary = dict(registered=len(registrations), packages=len(objects), candidates=len(models),
                   with_c=sum(any(f.endswith(".c") for f in p["sources"]) for p in objects),
                   with_xml=sum(p["xml"] for p in objects), issues=sum(bool(p["issues"]) for p in objects))
    return dict(version=VERSION, summary=summary, warnings=warnings, objects=objects, models=models)
