"""Controlled dispatch through the reviewed HoB Sequence 0 object."""
import hashlib
import re
import struct
import sys
import tempfile
from pathlib import Path

import assets
import decode
from elf_reader import Object, require
import run_task
from sequence import inspect
import timeline
import voice

DIGEST = "0ba876f9337c37db2c537306fe6c872c93b155a447050bc1862c92a5cbd991f7"


def image():
    obj = Object(assets.local("sequences/seq_0.prg.o").read_bytes(), ".data")
    require(obj.section(obj.index[".note.fonts"], 7) == bytes([1, 0]), "Unexpected font order")
    require(hashlib.sha256(obj.payload).hexdigest() == DIGEST,
            "Unreviewed Sequence 0. Check the HoB NTSC 1.0 build and review changes before execution.")
    return obj.payload


def legacy_font_selector():
    """Recover the byte selected by CHAN_4826's layer-as-channel fallthrough.

    The N64 computes Fonts_0 + count - 126, landing inside the big-endian
    offset table. Read the actual local object when present; the generated
    assembler is sufficient to derive its offset table without any other
    sequence payloads. Refuse unreviewed selector targets.
    """
    binary = assets.local("sequence_font_table.o")
    if binary.is_file():
        obj = Object(binary.read_bytes())
        symbols = [(value, section) for name, value, _, section in obj.symbols
                   if name == "gSequenceFontTable"]
        require(symbols == [(0, obj.ro)], "Unexpected sequence font table base")
        table = obj.payload
        first = int.from_bytes(table[:2], "big")
        require(first + 3 <= len(table) and table[first:first+3] == bytes([2, 1, 0]),
                "Unexpected Sequence 0 font entries")
        prefix = table[:first]
    else:
        text = assets.local("sequence_font_table.s").read_text()
        header = re.findall(r"^\s*\.half Fonts_(\d+) - gSequenceFontTable\s*$", text, re.M)
        blocks = re.split(r"^Fonts_(\d+):[ \t]*$", text, flags=re.M)
        require(header == [str(i) for i in range(len(header))] and
                blocks[1::2] == header and header, "Unexpected font table assembly")
        first = offset = len(header) * 2
        offsets = []
        for number, body in zip(blocks[1::2], blocks[2::2]):
            offsets.append(offset)
            count = None
            for line in body.splitlines():
                line = line.strip()
                if not line or line.startswith(".balign"):
                    continue
                m = re.fullmatch(r"\.byte (\d+)", line)
                if m:
                    require(count is None, "Duplicate font count")
                    count = int(m[1])
                    offset += 1
                    continue
                m = re.fullmatch(r'\.incbin "[^"]+", (0x[0-9A-Fa-f]+|\d+), (\d+)', line)
                require(m and count == int(m[2]), "Unexpected font table directive")
                if number == "0":
                    require(count == 2, "Unexpected Sequence 0 font count")
                offset += int(m[2])
            require(count is not None and offset == offsets[-1] + 1 + count,
                    "Unexpected font table block")
        prefix = b"".join(struct.pack(">H", offset) for offset in offsets)
    index = first + 2 - 126
    require(0 <= index < len(prefix) and prefix[index] == 1,
            "Review Sequence 0 legacy font selector")
    return prefix[index]


def generate():
    data = image()
    lines = [",".join(map(str, data[i:i+32])) for i in range(0, len(data), 32)]
    target = decode.BUILD / "seq0.h"
    text = "static const unsigned char original[] = {\n" + ",\n".join(lines) + "\n};\n"
    from sfx_catalog import catalog
    text += "static const unsigned short knownIds[] = {" + ",".join(map(str, catalog())) + "};\n"
    import sfx_scan
    text += f"static const unsigned legacyFont126 = {legacy_font_selector()};\n"
    slots = sfx_scan.effects(0)
    require(len(slots) > 133, "Missing voice effect 133")
    text += f"static const unsigned emptyVoice133 = {int(slots[133] is None)};\n"
    if not target.exists() or target.read_text() != text:
        target.write_text(text)


def run(runner, effect, mode, request_id=0xffffffff, tasks=120):
    header, data = voice.payload(effect, 1, 1, 64)
    packet = struct.pack("<5I", tasks * 544, 1, 23 + mode, 0, request_id) + header + bytes(56) + data
    with tempfile.TemporaryDirectory(dir=decode.BUILD) as tmp:
        source, result = Path(tmp) / "sequence", Path(tmp) / "pcm"
        source.write_bytes(packet)
        proc = run_task.execute(*runner, source, result, check=True, timeout=60, stdout=-1)
        return result.read_bytes(), proc.stdout.decode()


def main():
    name, effect = assets.load()[136]
    assets.verify(name, effect)
    runner = run_task.prepare_runner("seq0")
    silent, idle = run(runner, effect, 0)
    require(not any(silent) and "voice," not in idle, "Unrequested audio")
    started = {int(row.split(",")[5]) for row in idle.splitlines() if row.startswith("op,1,1,")}
    require(started == set(range(16)), "Expected all 16 channel scripts")
    print("[PASS] Sequence 0 initialized all 16 channels and stayed silent without a trigger")

    timeline.OUTPUT = decode.BUILD / "rendered" / "sequence-zero"
    single, trace = run(runner, effect, 1)
    repeated, second = run(runner, effect, 2)
    require(run(runner, effect, 1) == (single, trace), "Clean restart changed audio or trace")
    # Keep both starts on the same sub-update within the 544-frame task.
    distance = 61 * 544 * 4
    require(not any(single[distance:]) and repeated == single[:distance] + single[:-distance],
            "Retrigger changed audio")
    for title, pcm, log, starts in (("01-hello", single, trace, [11]),
                                    ("02-hello-twice", repeated, second, [11, 194])):
        *_, voices, rows = inspect(pcm, log, title, 120)
        events = [tuple(map(int, row.split(",")[1:])) for row in log.splitlines()
                  if row.startswith("op,")]
        for level, pc, op, layer in ((1, 0x5FD9, 0xE4, -1), (1, 0x6AA4, 0x88, -1),
                                     (2, 0x6AA8, 0xC2, 0), (2, 0x6AAC, 0x48, 0)):
            actual = [t for t, *data in events if data == [level, pc, op, 14, layer]]
            require(actual == starts, f"Unexpected routing at {pc:#x}: {actual}")
        require(set(voices) == {s+i for s in starts for i in range(53)} and
                all(len(v) == 1 and v[0][2] == 12288 for v in voices.values()),
                "Expected one 12 kHz voice at each greeting")
        timeline.save(title, pcm)
        (timeline.OUTPUT / (title + ".csv")).write_text("\n".join(rows) + "\n")
    print("[PASS] Channel 14 / layer 0 / effect 136, sequence writes, repeated trigger and clean restart")


if __name__ == "__main__":
    generate() if sys.argv[1:] == ["generate"] else main()
