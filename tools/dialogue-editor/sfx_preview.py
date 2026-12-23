"""Resolve a representative WAV for supported sequence 0 patterns."""
import re
from xml.etree import ElementTree as ET


def local_file(root, relative):
    for base in (root, root / "extracted/ntsc-1.0"):
        path = base / "assets/audio" / relative
        if path.is_file():
            return path
    return None


def xml(root, name):
    path = local_file(root, name)
    if path:
        try:
            return ET.parse(path).getroot()
        except (ET.ParseError, OSError):
            pass
    return ET.Element("missing")


def samples(root, number):
    bank = xml(root, f"samplebanks/SampleBank_{number}.xml")
    paths = {}
    for entry in bank.iter("Sample"):
        match = re.fullmatch(r"\$\(BUILD_DIR\)/assets/audio/(samples/[\w/-]+(?:\.half)?)\.aifc",
                             entry.get("Path", ""))
        if match:
            path = local_file(root, match[1] + ".wav")
            if path and path.resolve().is_relative_to(root.resolve()):
                paths[entry.get("Name")] = path
    return paths


def blocks(text):
    text = re.sub(r"/\*.*?\*/|//[^\n]*", "", text, flags=re.S)
    sections = re.split(r"(?m)^\.(?:channel|array|layer)\s+(\w+)", text)
    return dict(zip(sections[1::2], sections[2::2]))


def resolve(channel, name, ids, sections, effects, instruments):
    body = sections.get(channel, "")
    if "DUMMY" in name:
        return None

    # These voice dispatchers patch the note using the low byte of the SFX ID.
    # seqplayer.c indexes effects as (layer transpose << 6) + semitone.
    if channel in ("CHAN_6520", "CHAN_6562"):
        base, first, count = (("NA_SE_VO_TA_SLEEP", 64 + 25, 39) if channel == "CHAN_6520"
                              else ("NA_SE_VO_Z1_OPENDOOR", 128, 6))
        if base not in body or base not in ids or name not in ids:
            return None
        offset = ids[name] - ids[base]
        if 0 <= offset < count:
            return effects.get(f"EFFECT_{first + offset}")
        return None

    # Take the first effect of a named voice variant array.
    array = re.search(r"\bldptr\s+(ARRAY_\w+)", body)
    if array and name.startswith("NA_SE_VO_"):
        effect = re.search(r"\.byte\s+SF0_(EFFECT_\w+)", sections.get(array[1], ""))
        if effect:
            return effects.get(effect[1])

    # Inspect the first explicitly loaded layer. Avoid guessing from filenames.
    layer = re.search(r"\bldlayer\s+\d+,\s*(LAYER_\w+)", body)
    if not layer:
        return None
    notes = sections.get(layer[1], "")
    note = re.search(r"\bnote(?:dv|vg|dvg)\s+([^,\n]+)", notes)
    if not note:
        return None
    effect = re.search(r"SF0_(EFFECT_\w+)", note[1])
    if effect:
        return effects.get(effect[1])
    setup = body[:layer.start()] + "\n" + notes[:note.start()]
    programs = re.findall(r"\binstr\s+(\w+)", setup)
    if programs:
        return instruments.get(programs[-1])
    if name.startswith("NA_SE_VO_"):
        pitch = re.fullmatch(r"PITCH_([A-G]F?)(\d)", note[1].strip())
        shift = re.search(r"\btranspose\s+(\d+)", notes[:note.start()])
        if pitch:
            key = pitch[1]
            semitone = "C D EF G A B".index(key[0]) - int(key.endswith("F"))
            index = 64 * (int(shift[1]) if shift else 0) + 12 * int(pitch[2]) + semitone - 9
            return effects.get(f"EFFECT_{index}")
    return None


def preview_files(root):
    sequence = local_file(root, "sequences/seq_0.prg.seq")
    if not sequence:
        return {}
    sections = blocks(sequence.read_text())
    effects, instruments, banks = {}, {}, {}
    for number in (0, 1):
        font = xml(root, f"soundfonts/Soundfont_{number}.xml")
        match = re.search(r"SampleBank_(\d+)\.xml$", font.get("SampleBank", ""))
        if not match:
            continue
        if match[1] not in banks:
            banks[match[1]] = samples(root, match[1])
        paths = banks[match[1]]
        if number == 0:
            effects = {e.get("Name"): paths.get(e.get("Sample")) for e in font.iter("Effect")}
        for inst in font.iter("Instrument"):
            # Multi-sample instruments need pitch range selection.
            if not (inst.get("SampleLo") or inst.get("SampleHi")):
                instruments[f"SF{number}_{inst.get('Name')}"] = paths.get(inst.get("Sample"))

    result = {}
    for table in (root / "include/tables/sfx").glob("*bank_table.h"):
        entries = re.findall(r"(?:/\*\s*(0x[\dA-Fa-f]+)\s*\*/\s*)?DEFINE_SFX\(\s*(CHAN_\w+),\s*(NA_SE_\w+)",
                             table.read_text())
        ids = {name: int(code, 16) for code, _, name in entries if code}
        for _, channel, name in entries:
            path = resolve(channel, name, ids, sections, effects, instruments)
            if path:
                result[name] = path
    return result
