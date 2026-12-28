"""Dry interpreter fixtures. No ROM or external sequence input."""
import struct
import tempfile
from pathlib import Path

import decode
import instruments
import run_task
import timeline
import voice
from elf_reader import require


def render(runner, test):
    _, sample, envelope, details = instruments.parameters({"instrument": 52, "note": "C4"})
    header, data = voice.payload(sample, 1, 1, 64, True)
    packet = struct.pack("<5I", 544 * (640 if test == 14 else 180), 1, 8 + test, 0, 0xffffffff) + header
    packet += struct.pack("<4I", sample["start"], 1, envelope, 1) + details
    if test == 13:
        alt, _, other = instruments.select(53, "C4")
        require(other == sample and len(alt["points"]) <= 8, "Instrument 53 must share sample and tuning")
        packet += struct.pack("<h", alt["decay"]) + b"".join(
            struct.pack("<hh", *p) for p in alt["points"]).ljust(32, b"\0")
    packet += data
    with tempfile.TemporaryDirectory(dir=decode.BUILD) as tmp:
        source, result = Path(tmp) / "sequence", Path(tmp) / "pcm"
        source.write_bytes(packet)
        proc = run_task.execute(*runner, source, result, check=True, timeout=60, stdout=-1)
        return result.read_bytes(), proc.stdout.decode()


# Independently expected synthesis steps. Start with tempo 120, then run
# each score at its own BPM. A step is one of three slices of a 544-frame task.
CASES = (
    ("01-single", [1], 181),
    ("02-short-gate", [1], 181),
    ("03-long-sustain", [1], 360),
    ("04-repeat-120", [1, 61, 121], 181),
    ("05-overlap", [1, 46], 181),
    ("06-repeat-080", [1, 91, 181], 271),
    ("07-repeat-160", [1, 46, 91], 136),
)


def inspect(pcm, log, name, tasks):
    voices, routes = {}, []
    require(len(pcm) == 544 * tasks * 4 and any(pcm) and not any(pcm[-32000:]), name + " PCM")
    require(not any(pcm[:176 * 4]), "Note started before first tempo crossing")
    notes, ends, levels = [], [], set()
    rates = set()
    rows = ["type,step,frame,level,pc,opcode,slot,left_target,rate_q15,channel,layer,right_target"]
    for line in log.splitlines():
        kind, *fields = line.split(",")
        step, index, a, b, *extra = map(int, fields)
        frame = timeline.frame(step)
        if kind == "op":
            channel, layer = extra
            require((channel >= 0) == (index >= 1) and (layer >= 0) == (index == 2), "Unknown route")
            levels.add(index)
            if index == 2 and b in (39, 46):
                notes.append(step)
                routes.append((channel, layer))
            if index == 2 and a == 40 and b == 255:
                ends.append(step)
            rows.append(f"op,{step},{frame},{('sequence','channel','layer')[index]},{a},{b},,,,{channel if channel >= 0 else ''},{layer if layer >= 0 else ''},")
        else:
            require(kind == "voice" and 0 <= index < 8 and 0 < b < 65536, "Invalid snapshot")
            voices.setdefault(step, []).append((a, extra[0], b))
            if step == 50:
                rates.add(b)
            rows.append(f"voice,{step},{frame},,,,{index},{a},{b},,,{extra[0]}")
    require(levels == {0, 1, 2}, "Missing interpreter level")
    return notes, ends, rates, routes, voices, rows


def check(test, pcm, log):
    name, starts, end = CASES[test]
    notes, ends, rates, _, _, rows = inspect(pcm, log, name, 180)
    require(notes == starts and ends == [end],
            f"{name} timing: {notes}, end {ends}")
    if test == 4:
        require(len(rates) == 2, "Two pitches must overlap")
    timeline.save(name, pcm)
    (timeline.OUTPUT / (name + ".csv")).write_text("\n".join(rows) + "\n")
    print(f"[PASS] {name} starts {starts}, layer end {end}")


def main():
    _, sample, _, _ = instruments.parameters({"instrument": 52, "note": "C4"})
    require(sample["count"] and sample["sample"] == instruments.select(52, "G4")[2]["sample"],
            "Expected one looping sample covering C4 and G4")
    runner = run_task.prepare_runner(True)
    timeline.OUTPUT = decode.BUILD / "rendered" / "sequence"
    renders = []
    for test in range(len(CASES)):
        pcm, log = render(runner, test)
        check(test, pcm, log)
        renders.append(pcm)
    require(renders[0] == render(runner, 0)[0], "Fresh process changed PCM")
    require(not any(renders[1][64000:]) and any(renders[0][64000:96000])
            and any(renders[2][192000:240000]), "Gate or sustain duration")
    require(renders[4][:timeline.frame(46)*4] == renders[0][:timeline.frame(46)*4]
            and renders[4] != renders[0], "Overlap onset")
    control = timeline.render(runner, [], {"duration": 3.06, "voices": [
        {"instrument": 52, "note": "C4", "volume": (100/127)**2,
         "start": timeline.frame(1)/32000, "stop": timeline.frame(181)/32000}
    ]})
    require(control == renders[0], "Sequence differs from matched timeline control")
    timeline.save("00-timeline-control", control)
    print("[PASS] 7 sequences, repeatability and bit-identical timeline control")


if __name__ == "__main__":
    main()
