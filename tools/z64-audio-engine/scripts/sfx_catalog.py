"""Names and IDs for the pinned NTSC Sequence 0."""
from pathlib import Path
import re
from elf_reader import require


def catalog():
    root = Path(__file__).resolve().parents[3] / "include/tables/sfx"
    names = {}
    for path in sorted(root.glob("*bank_table.h")):
        for ident, name in re.findall(r"/\* (0x[\dA-Fa-f]+) \*/ DEFINE_SFX\([^,]+, (\w+),", path.read_text()):
            if "DUMMY" not in name:
                key = int(ident, 16)
                require(names.setdefault(key, name) == name, "Conflicting SFX names")
    require(len(names) == 1153, f"Review SFX catalog ({len(names)} IDs)")
    return dict(sorted(names.items()))
