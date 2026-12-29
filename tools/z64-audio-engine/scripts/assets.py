"""Inspect built HoB audio objects without invoking the ROM linker."""
import argparse
import math
import os
from pathlib import Path
import re
import struct
import sys
import wave

from elf_reader import Object, require, span

ROOT = Path(__file__).resolve().parents[1]
REPO = ROOT.parents[1]
AUDIO = Path(os.environ.get("AUDIO_DIR") or REPO / "build/ntsc-1.0/assets/audio")
PACKET = ROOT / "build/hello.z64a"
HELLO = "ZORABAN_GIRL_HELLO"


def local(path):
    candidate = AUDIO / path
    flat = AUDIO / candidate.name
    if not candidate.is_file() and flat.is_file():
        return flat
    return candidate


def read_effect(font, targets, bank, pos, allow_small=False):
    header, tuning = struct.unpack(">If", span(font, pos, 8))
    if not header:
        require(tuning == 0 and pos not in targets, "Invalid empty slot")
        return None
    require(math.isfinite(tuning) and tuning > 0, "Invalid tuning")
    require(header % 4 == 0 and pos in targets, "Invalid sample pointer")
    flags, offset, loop, book = struct.unpack(">4I", span(font, header, 16))
    size = flags & 0xffffff
    require((flags >> 28 == 0 or (allow_small and flags >> 28 == 3)) and size > 0, "Expected ADPCM")
    sample = targets[header + 4]
    require(sample.startswith("SampleBank_0_") and sample.endswith("_Off"), "Invalid sample")
    require(book and loop and not (book % 4 or loop % 4), "Invalid book or loop")
    order, predictors = struct.unpack(">II", span(font, book, 8))
    require(order and predictors, "Empty ADPCM book")
    start, end, count, _ = struct.unpack(">4I", span(font, loop, 16))
    # NTSC endpoint metadata can include the even-byte padding.
    small = flags >> 28 == 3
    stride = 5 if small else 9
    extra = (3 if small else 1) if not count else 0
    require(start <= end <= (size // stride) * 16 + extra, "Invalid loop interval")
    parts = (span(bank, offset, size), span(font, book, 8 + order * predictors * 16),
             span(font, loop, 48 if count else 16))
    return dict(small=small, header=header, sample=sample, offset=offset, size=size, tuning=tuning,
                book=book, book_name=targets[header + 12], order=order, predictors=predictors,
                loop=loop, loop_name=targets[header + 8], start=start, end=end, count=count,
                parts=parts)


def load():
    sf = Object(local("soundfonts/Soundfont_0.o").read_bytes())
    bank = Object(local("samplebanks/SampleBank_0.o").read_bytes())
    font, targets = sf.relocate(bank)
    names = {int(i): name for name, i in re.findall(
        r"^#define\s+(SF0_EFFECT_\w+)\s+(\d+)", local("soundfonts/Soundfont_0.h").read_text(), re.M)}
    counts = []
    for name, stride in (("INSTRUMENT_PTR_LIST", 4), ("DRUMS_PTR_LIST", 4), ("SFX_LIST", 8)):
        base, length = sf.absolute["SF0_" + name]
        require(length % stride == 0, "Invalid list size")
        span(font, base, length)
        counts.append(length // stride)
    require(int.from_bytes(font[4:8], "big") == base, "Incorrect SFX list")
    effects = []
    for i in range(counts[-1]):
        effect = read_effect(font, targets, bank.payload, base + i * 8)
        effects.append((names.get(i, "unnamed"), effect))
    print(f"Font 0 | {counts[0]} instrument slots, {counts[1]} drums, {counts[2]} effects "
          f"({sum(e is None for _, e in effects)} empty) | {len(targets)} relocations")
    print(f"Bank 0 | {len(bank.payload)} bytes")
    return effects


def reference(data, allow_small=False):
    require(data[:4] == b"FORM" and data[8:12] == b"AIFC" and
            int.from_bytes(data[4:8], "big") == len(data) - 8, "Invalid AIFC")
    pos = 12
    chunks = {}
    while pos < len(data):
        tag, size = struct.unpack(">4sI", span(data, pos, 8))
        chunk = span(data, pos + 8, size)
        if tag == b"APPL" and chunk.startswith(b"stoc\x0bVADPCMCODES"):
            version, order, predictors = struct.unpack(">HHH", span(chunk, 16, 6))
            require(version == 1, "Unsupported codebook")
            chunks["book"] = struct.pack(">II", order, predictors) + chunk[22:]
        elif tag == b"APPL" and chunk.startswith(b"stoc\x0bVADPCMLOOPS"):
            require(len(chunk) == 64 and chunk[16:20] == struct.pack(">HH", 1, 1), "Unsupported loop metadata")
            chunks["loop"] = chunk[20:]
        elif tag == b"SSND":
            offset, _ = struct.unpack(">II", span(chunk, 0, 8))
            chunks["sample"] = span(chunk, 8 + offset, size - 8 - offset)
        elif tag == b"COMM":
            require(chunk[18:22] == b"ADP9" or (allow_small and chunk[18:22] == b"ADP5"), "Expected ADPCM")
            chunks["codec"] = chunk[18:22]
            chunks["frames"] = int.from_bytes(chunk[2:6], "big")
            exponent, mantissa = struct.unpack(">HQ", span(chunk, 8, 10))
            require(16383 <= exponent <= 16400 and mantissa >= 1 << 63, "Invalid sample rate")
            chunks["rate"] = round(mantissa * 2 ** (exponent - 16383 - 63))
        pos += 8 + size + size % 2
    require(pos == len(data), "Missing chunk padding")
    return chunks


def verify(name, effect):
    require(name == "SF0_EFFECT_" + HELLO and effect and
            effect["sample"] == "SampleBank_0_SAMPLE_" + HELLO + "_Off", "Unexpected effect 136")
    path = "samples/SampleBank_0/zoraban_girl_hello"
    ref = reference(local(path + ".aifc").read_bytes())
    sample, book, loop = effect["parts"]
    require(sample == ref["sample"] and book == ref["book"], "AIFC sample or codebook mismatch")
    wav = local(path + ".wav")
    if not wav.is_file():
        wav = REPO / "assets/audio" / (path + ".wav")
    with wave.open(str(wav), "rb") as source:
        require(source.getparams()[:4] == (1, 2, 12000, 3552), "Unexpected WAV metadata")
    require(ref["frames"] == 3552 and len(sample) == 1998 and effect["tuning"] == 0.375
            and loop == struct.pack(">4I", 0, 3552, 0, 0), "Unexpected greeting metadata")
    print("[PASS] Effect 136 | AIFC payload and codebook identical | WAV 3552 frames at 12000 Hz")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("action", choices=["inspect", "prepare", "test"])
    parser.add_argument("--font", type=int, choices=[0], default=0)
    parser.add_argument("--effect", type=int)
    parser.add_argument("--instrument")
    args = parser.parse_args()
    if args.instrument is not None:
        import instruments
        require(args.effect is None, "Select either EFFECT or INSTRUMENT")
        return instruments.describe(args.instrument)
    effects = load()
    if args.action == "inspect":
        if args.effect is not None:
            require(0 <= args.effect < len(effects), "Effect outside font")
        for i, (name, effect) in enumerate(effects):
            if args.effect is None or i == args.effect:
                print(i, name, effect["sample"] if effect else "(empty)")
                if effect and args.effect is not None:
                    print(("  ADPCM header {header:#x}, bank offset {offset:#x}, {size} bytes, tuning {tuning}\n"
                           "  {book_name} at {book:#x}, order {order}, predictors {predictors}\n"
                           "  {loop_name} at {loop:#x}, frames [{start}, {end}), count {count}").format(**effect))
        return
    name, effect = effects[136]
    require(effect and name == "SF0_EFFECT_" + HELLO, "Missing greeting")
    if args.action == "test":
        verify(name, effect)
    parts = effect["parts"]
    PACKET.parent.mkdir(exist_ok=True)
    PACKET.write_bytes(struct.pack(">4sIII", b"Z64A", *map(len, parts)) + b"".join(parts))
    print("Prepared", PACKET)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, IndexError, OSError, EOFError, wave.Error) as error:
        sys.exit(f"Audio assets: {error}. Check the local NTSC 1.0 audio build.")
