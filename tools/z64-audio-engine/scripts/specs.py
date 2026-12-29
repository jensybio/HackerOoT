"""Read the same working names that a C debug menu can include."""
from pathlib import Path
import re

TABLE = Path(__file__).resolve().parents[1] / "include" / "spec_names.inc"
NAMES = {int(i): name for i, name in re.findall(r'^Z64_SPEC\((\d+), "([^"]+)"\)$', TABLE.read_text(), re.M)}
if tuple(NAMES) != tuple(range(18)) or len(set(NAMES.values())) != 18:
    raise ValueError("Invalid spec name table")
SUPPORTED = tuple(NAMES)


def timing(spec):
    """Nominal NTSC rate and stereo frames per task."""
    return (22050, 368) if spec == 16 else (32000, 544)


def resolve(value):
    for i, name in NAMES.items():
        if value.casefold() == name.casefold() or (value.isdecimal() and int(value) == i):
            return i
    raise ValueError("Unknown spec")


if __name__ == "__main__":
    for i, name in NAMES.items():
        print(f"{i:2}  {name}" + ("" if i in SUPPORTED else " (pending)"))
