"""Read the built soundfont, preserving the game's inclusive normal range."""
from functools import lru_cache
import re
import struct

import assets
from elf_reader import Object, require, span


def semitone(name):
    match = re.fullmatch(r"([A-Ga-g])([#b]?)([0-9]|10)", str(name))
    require(match, "Use a note like C4, F#4 or Bb3")
    letter, accidental, octave = match.groups()
    key = 12 * int(octave) + "C D EF G A B".index(letter.upper()) - 9
    key += {"#": 1, "b": -1, "": 0}[accidental]
    require(-9 <= key <= 116, "Outside the game's pitch table")
    return key % 128


@lru_cache(maxsize=3)
def catalog(font_id=0, allow_small=False):
    sf = Object(assets.local(f"soundfonts/Soundfont_{font_id}.o").read_bytes())
    bank = Object(assets.local("samplebanks/SampleBank_0.o").read_bytes())
    font, targets = sf.relocate(bank)
    base, size = sf.absolute[f"SF{font_id}_INSTRUMENT_PTR_LIST"]
    require(size % 4 == 0, "Invalid instrument list")
    result = []
    for pos in range(base, base + size, 4):
        addr, = struct.unpack(">I", span(font, pos, 4))
        if not addr:
            result.append(None)
            continue
        _, lo, hi, decay, env = struct.unpack(">4BI", span(font, addr, 8))
        label = targets[addr + 4]
        offset, length = sf.absolute[label]
        require(offset == env and 0 < length <= 32 and length % 4 == 0, "Invalid envelope")
        points = list(struct.iter_unpack(">hh", span(font, env, length)))
        require(lo <= hi < 128, "Invalid instrument range")
        zones = []
        for low, high, field in ((0, lo-1, 8), (lo, hi, 16), (hi+1, 127, 24)):
            if low > high:
                continue
            entry = addr + field
            header, tuning = struct.unpack(">If", span(font, entry, 8))
            require(header and entry in targets, "Missing sample")
            codec = span(font, header, 1)[0] >> 4
            if codec and not (allow_small and codec == 3):
                sample = dict(codec=codec, sample=targets[header+4], tuning=tuning)
            else:
                sample = assets.read_effect(font, targets, bank.payload, entry, allow_small)
            zones.append((low, high, sample))
        result.append(dict(lo=lo, hi=hi, name=targets[pos], label=label, points=points, decay=decay, zones=zones))
    return result


def get(index):
    data = catalog()
    require(type(index) is int and 0 <= index < len(data) and data[index], "Empty or invalid instrument")
    return data[index]


def select(index, note):
    instrument = get(index)
    key = semitone(note)
    sample = next(s for lo, hi, s in instrument["zones"] if lo <= key <= hi)
    require("codec" not in sample, f"{note} requires unsupported codec {sample.get('codec')}")
    return instrument, key, sample


def describe(index):
    if index == "all":
        for i, inst in enumerate(catalog()):
            print(i, inst["name"] if inst else "(empty)")
        return
    inst = get(int(index))
    print(inst["name"], "decay index", inst["decay"], inst["label"], inst["points"])
    for lo, hi, sample in inst["zones"]:
        print(f"  pitch indices {lo}..{hi}", sample["sample"], "tuning", sample["tuning"])
        if "codec" in sample:
            print("  unsupported codec", sample["codec"])
        else:
            print("  ADPCM", sample["size"], "bytes", "loop" if sample["count"] else "one shot",
                  sample["start"], sample["end"])


# Each listening pair changes one ramp, hold level or stop parameter.
HOLD = (-1, 0)
PRESETS = {
    "steady": [(1, 32700), HOLD],
    "slow-attack": [(236, 32700), HOLD],
    "fast-decay": [(1, 32700), (24, 18000), HOLD],
    "slow-decay": [(1, 32700), (236, 18000), HOLD],
    "low-sustain": [(1, 32700), (48, 15000), HOLD],
    "high-sustain": [(1, 32700), (48, 28000), HOLD],
}


def parameters(item):
    # Sequence layer portamento selects one zone at the higher pitch index.
    key = semitone(item["note"])
    spec = item.get("expression", {})
    require(isinstance(spec, dict), "Invalid expression")
    glide = spec.get("glide", {})
    require(isinstance(glide, dict), "Invalid glide")
    target = glide.get("to", item["note"])
    zone = target if semitone(target) > key else item["note"]
    inst, _, sample = select(item["instrument"], zone)
    name = item.get("envelope", "original")
    points = []
    if name in ("flat", "default", "attack"):
        env = ("flat", "default", "attack").index(name)
    else:
        env = 3
        points = inst["points"] if name == "original" else PRESETS[name]
    index = item.get("decayIndex", inst["decay"] or 240)
    require(type(index) is int and 1 <= index <= 255, "Invalid decay index")
    data = b"".join(struct.pack("<hh", *p) for p in points).ljust(32, b"\0")
    return inst["name"] + " " + item["note"], sample, env, struct.pack("<II", key+1, index) + data
