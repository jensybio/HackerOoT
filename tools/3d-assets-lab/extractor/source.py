"""Read-only inventory of C declarations, not a C preprocessor or renderer."""
import re
from pathlib import Path

TYPES = (
    "Vtx", "Gfx", "u8", "u16", "u32", "u64", "StandardLimb", "LodLimb",
    "SkinLimb", "SkeletonHeader", "FlexSkeletonHeader", "AnimationHeader",
    "LinkAnimationHeader", "JointIndex", "s16",
)
DECLARATION = re.compile(
    r"\b(" + "|".join(TYPES) + r")\s+(\w+)\s*(\[[^\]]*\])?\s*(?==|;)"
)
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
DEFAULT_ASSET = "assets/objects/object_zoraban_girl"


def asset_inventory(repo: Path, relative: str = DEFAULT_ASSET) -> dict:
    repo = repo.resolve()
    folder = (repo / relative).resolve()
    if not folder.is_relative_to(repo) or not folder.is_dir():
        raise ValueError(f"Asset directory missing or outside repo: {relative}")
    symbols = {}
    files = []
    for path in sorted(folder.rglob("*")):
        if not path.is_file() or path.suffix.lower() not in {".c", ".h", ".png"}:
            continue
        if not path.resolve().is_relative_to(repo):
            raise ValueError(f"Asset file outside repo: {path}")
        name = path.relative_to(repo).as_posix()
        files.append(name)
        if path.suffix not in {".c", ".h"}:
            continue
        source = COMMENT.sub("", path.read_text(encoding="utf-8"))
        for match in DECLARATION.finditer(source):
            kind, symbol, _ = match.groups()
            item = symbols.setdefault((kind, symbol), {"type": kind, "name": symbol, "files": []})
            if name not in item["files"]:
                item["files"].append(name)
    return {
        "asset": folder.relative_to(repo).as_posix(),
        "files": files,
        "symbols": sorted(symbols.values(), key=lambda s: (s["type"], s["name"])),
        "scope": "Declaration inventory only; no geometry, texture or animation decoding.",
    }
