"""Reviewed instrument and synthetic routes in the pinned Sequence 0."""
import struct
import tempfile
from pathlib import Path

import decode
import instruments
import run_task
import sequence
import timeline
import voice
from elf_reader import require

# name, font-zero instrument slots, channel, layers, number of 544-frame tasks
CASES = {
    0x1801: ("01-sword-swing", (27,), 3, 1, 80),
    0x4808: ("02-decide", (84,), 11, 2, 100),
    0x4809: ("03-cursor", (), 11, 1, 70),
    0x2857: ("04-wind-trap", (60,), 5, 2, 200),
    0x087A: ("05-magic-wind", (60, 13, 68), 0, 3, 450),
}


def packet(ident, slots, tasks, seed):
    out = bytearray(struct.pack("<4I", tasks*544, len(slots) or 1, 29, seed))
    if not slots:
        return out + struct.pack("<II", 0, ident) + bytes(80+32)
    for index in slots:
        inst, _, sample = instruments.select(index, "C4")
        require(len(inst["zones"]) == 1, "Expected single-zone instrument")
        header, data = voice.payload(sample, 1, 1, 64, True)
        out += struct.pack("<II", 0, ident) + header
        out += struct.pack("<6I", sample["start"], bool(sample["count"]), 3, 1, index, inst["decay"])
        out += b"".join(struct.pack("<hh", *p) for p in inst["points"]).ljust(32, b"\0") + data
    return out


def render(runner, ident, name, seed=0x12345678):
    _, slots, channel, layers, tasks = CASES[ident]
    with tempfile.TemporaryDirectory(dir=decode.BUILD) as tmp:
        source, result = Path(tmp) / "sequence", Path(tmp) / "pcm"
        source.write_bytes(packet(ident, slots, tasks, seed))
        proc = run_task.execute(*runner, source, result, check=True, timeout=60, stdout=-1)
        pcm, trace = result.read_bytes(), proc.stdout.decode()
    ops, io, sources, events = [], [], {}, []
    for line in trace.splitlines():
        kind, *args = line.split(",")
        fields = tuple(map(int, args))
        if kind == "source":
            t, slot, instrument, split = fields
            sources[t, slot] = instrument, split
        elif kind == "io":
            io.append(fields)
        else:
            events.append(line)
            if kind == "op" and fields[1] == 2 and fields[3] < 192:
                ops.append(fields)
    _, _, _, _, voices, rows = sequence.inspect(pcm, "\n".join(events), name, tasks)
    require((11, channel, 0, 1) in io and (11, channel, 4, ident & 255) in io, "SFX routing")
    require({(op[4], op[5]) for op in ops} == {(channel, j) for j in range(layers)}, "Layer routing")
    require(max(map(len, voices.values())) >= layers, "Missing simultaneous voices")
    require({inst for inst, _ in sources.values()} == set(slots or (131,)), "Wrong instruments")
    if ident == 0x4808:
        require([sum(op[5] == j for op in ops) for j in range(2)] == [7, 7] and
                next(op[0] for op in ops if op[5] == 1) == 22, "Missing delayed layer")
    elif ident == 0x2857:
        require((359, channel, 0, 0) in io and 359 in voices and 359 < max(voices) < 550,
                "Sustained wind did not release")
    elif ident == 0x087A:
        require(any(split for _, split in sources.values()) and max(voices) > 1058, "Wind tail or resampling")
    else:
        require(len({v[0][2] for v in voices.values()}) > 4, "Missing pitch glide")

    labels = {i: instruments.select(i, "C4")[2]["sample"] for i in slots}
    labels[131] = "square"
    timeline.save(name, pcm)
    with (timeline.OUTPUT / (name + ".csv")).open("w") as out:
        print(rows[0] + ",sfx_id,instrument,sample,two_parts", file=out)
        for row in rows[1:]:
            fields = row.split(",")
            extra = ",,"
            if fields[0] == "voice":
                inst, split = sources[int(fields[1]), int(fields[6])]
                extra = f"{inst},{labels[inst]},{split}"
            print(f"{row},{ident:#06x},{extra}", file=out)
    print(f"[PASS] {ident:#06x} channel {channel}, {layers} layer(s), {len(ops)} notes")
    return pcm


def suite(runner):
    timeline.OUTPUT = decode.BUILD / "rendered" / "layered"
    takes = {i: render(runner, i, case[0]) for i, case in CASES.items()}
    alternate = render(runner, 0x1801, "06-sword-variation", 0x12345679)
    require(alternate != takes[0x1801], "Different seeds gave identical sword PCM")
