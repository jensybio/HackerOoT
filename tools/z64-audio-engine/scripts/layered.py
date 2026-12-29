"""Reviewed instrument and synthetic routes in the pinned Sequence 0."""
import struct
import specs
import tempfile
from pathlib import Path

import decode
import instruments
import run_task
import sequence
import timeline
import voice
from elf_reader import require

# name, soundfont instrument slots, channel, layers, number of 544-frame tasks
CASES = {
    0x1801: ("01-sword-swing", (27,), 3, 1, 80),
    0x4808: ("02-decide", (84,), 11, 2, 100),
    0x4809: ("03-cursor", (), 11, 1, 70),
    0x2857: ("04-wind-trap", (60,), 5, 2, 200),
    0x087A: ("05-magic-wind", (60, 13, 68), 0, 3, 450),
}


ENEMIES = {
    0x3801: ("01-baby-dodongo-cry", (1,), 8, 1, 120),
    0x38FF: ("02-deku-wakeup", (10,), 8, 1, 90),
    0x3900: ("03-dead-hand-bite", (45, 5), 8, 2, 120),
    0x3901: ("04-dead-hand-walk", (5,), 8, 1, 90),
    0x3902: ("05-dead-hand-grip", (45, 6), 8, 2, 100),
}


def zones(font, slots):
    catalog = instruments.catalog(font, True)
    for index in slots:
        inst = catalog[index]
        for lo, hi, sample in inst["zones"]:
            part = 0 if hi < inst["lo"] else 2 if lo > inst["hi"] else 1
            yield index, inst, part, sample


def packet(ident, slots, tasks, seed):
    return pack(ident, list(zones(int(ident in ENEMIES), slots)), tasks, seed, 120 if ident == 0x2857 else 0)


def pack(ident, entries, tasks, seed, stop_task=0, room=0, profile=0):
    require(len(entries) <= 12, "Too many sample zones")
    out = bytearray(struct.pack("<6I", tasks * specs.timing(room >> 10)[1], len(entries) or 1, 29, seed, stop_task, room))
    if profile:
        out[20:24] = struct.pack("<I", room | 128)
        out += struct.pack("<I", profile)
    if not entries:
        return out + struct.pack("<II", 0, ident) + bytes(80+4+32)
    for index, inst, part, sample in entries:
        header, data = voice.payload(sample, 1, 1, 64, True)
        out += struct.pack("<II", 0, ident) + header
        out += struct.pack("<6I", sample["start"], bool(sample["count"]), 3, 1, index, inst["decay"])
        out += b"".join(struct.pack("<hh", *p) for p in inst["points"]).ljust(32, b"\0")
        out += bytes([inst["lo"], inst["hi"], part, 3 if sample["small"] else 0]) + data
    return out


def render(runner, ident, name, seed=0x12345678):
    _, slots, channel, layers, tasks = (ENEMIES if ident in ENEMIES else CASES)[ident]
    with tempfile.TemporaryDirectory(dir=decode.BUILD) as tmp:
        source, result = Path(tmp) / "sequence", Path(tmp) / "pcm"
        source.write_bytes(packet(ident, slots, tasks, seed))
        proc = run_task.execute(*runner, source, result, check=True, timeout=60, stdout=-1)
        pcm, trace = result.read_bytes(), proc.stdout.decode()
    ops, io, sources, events = [], [], {}, []
    for line in trace.splitlines():
        kind, *args = line.split(",")
        if kind in ("stop", "clamp"):
            continue
        fields = tuple(map(int, args))
        if kind == "source":
            t, slot, instrument, split, part, gain = fields
            sources[t, slot] = instrument, split, part, gain
        elif kind == "io":
            io.append(fields)
        else:
            events.append(line)
            if kind == "op" and fields[1] == 2 and fields[3] < 192:
                ops.append(fields)
    _, _, _, _, voices, rows = sequence.inspect(pcm, "\n".join(events), name, tasks)
    require((11, channel, 0, 1) in io and (11, channel, 4, (ident + 128) % 256 - 128) in io, "SFX routing")
    require({(op[4], op[5]) for op in ops} == {(channel, j) for j in range(layers)}, "Layer routing")
    require(max(map(len, voices.values())) >= layers, "Missing simultaneous voices")
    require({v[0] for v in sources.values()} == set(slots or (131,)), "Wrong instruments")
    if ident in ENEMIES:
        require((11, channel, 5, (ident >> 8) & 1) in io, "Incorrect upper index bit")
        expected = {0x3900: 22, 0x3901: 22, 0x3902: 16}.get(ident, 0)
        require({v[3] for v in sources.values()} == {expected}, "Unexpected gain")
        require(all(v[2] == 1 for v in sources.values()), "Unexpected sample zone")
    elif ident == 0x4808:
        require([sum(op[5] == j for op in ops) for j in range(2)] == [7, 7] and
                next(op[0] for op in ops if op[5] == 1) == 22, "Missing delayed layer")
    elif ident == 0x2857:
        require((359, channel, 0, 0) in io and 359 in voices and 359 < max(voices) < 550,
                "Sustained wind did not release")
    elif ident == 0x087A:
        require(any(v[1] for v in sources.values()) and max(voices) > 1058, "Wind tail or resampling")
    else:
        require(len({v[0][2] for v in voices.values()}) > 4, "Missing pitch glide")

    font = int(ident in ENEMIES)
    labels = {(i, part): (s["sample"], 3 if s["small"] else 0) for i, _, part, s in zones(font, slots)}
    labels[131, 1] = ("square", "synthetic")
    timeline.save(name, pcm)
    with (timeline.OUTPUT / (name + ".csv")).open("w") as out:
        print(rows[0] + ",sfx_id,instrument,sample,two_parts,font,zone,codec,gain", file=out)
        for row in rows[1:]:
            fields = row.split(",")
            extra = ",,,,,,"
            if fields[0] == "voice":
                inst, split, part, gain = sources[int(fields[1]), int(fields[6])]
                sample, codec = labels[inst, part]
                extra = f"{inst},{sample},{split},{font},{part},{codec},{gain}"
            print(f"{row},{ident:#06x},{extra}", file=out)
    print(f"[PASS] {ident:#06x} channel {channel}, {layers} layer(s), {len(ops)} notes")
    return pcm


def suite(runner):
    timeline.OUTPUT = decode.BUILD / "rendered" / "layered"
    takes = {i: render(runner, i, case[0]) for i, case in CASES.items()}
    alternate = render(runner, 0x1801, "06-sword-variation", 0x12345679)
    require(alternate != takes[0x1801], "Different seeds gave identical sword PCM")

def enemy_suite(runner):
    timeline.OUTPUT = decode.BUILD / "rendered" / "enemy"
    for ident, case in ENEMIES.items():
        render(runner, ident, case[0])
