"""Instrument rendering and controlled ocarina listening pairs."""
import argparse
import json
from pathlib import Path
import struct
import subprocess
import sys
import wave

import assets
import decode
from elf_reader import require
import instruments
import run_task
import timeline

OUTPUT = decode.BUILD / "rendered" / "instruments"


def save(name, pcm):
    OUTPUT.mkdir(parents=True, exist_ok=True)
    path = OUTPUT / (name + ".wav")
    with wave.open(str(path), "wb") as out:
        out.setparams((2, 2, 32000, 0, "NONE", ""))
        out.writeframes(decode.little_endian(pcm))
    print(path, flush=True)


def energy(pcm, start, end):
    section = pcm[round(start*128000):round(end*128000)]
    return sum(x*x for x, in struct.iter_unpack(">h", section))


def suite(runner):
    inst, key, sample = instruments.select(52, "C4")
    require(key == 39 and inst["decay"] == 235 and inst["points"] ==
            [(1, 0), (30, 32700), (690, 0), (-1, 0)], "Unexpected instrument 52")
    data, book, loop = sample["parts"]
    source = assets.local("samples/SampleBank_0/Sample115.aifc")
    ref = assets.reference(source.read_bytes())
    require(ref["sample"] == data and ref["book"] == book and ref["loop"] == loop[:12]+loop[16:]
            and ref["frames"] == 22976 and ref["rate"] == 32000, "Sample115 mismatch")
    require(instruments.semitone("F#4") == instruments.semitone("Gb4") == 45, "Pitch aliases")
    require(instruments.select(44, "B5")[1] == 62, "Zone boundary")
    try:
        instruments.select(44, "C6")
    except ValueError as exc:
        require("codec 3" in str(exc), "Wrong high zone")
    else:
        raise ValueError("Unsupported high zone accepted")
    print("[PASS] Sample115, Env1, pitch indices and sample zones")
    tone = dict(instrument=52, note="C4", volume=.55)

    def take(name, envelope, duration=2, **options):
        event = dict(tone, envelope=envelope, **options)
        pcm = timeline.render(runner, [], dict(duration=duration, voices=[event]))
        require(any(pcm), "Silent take " + name)
        save(name, pcm)
        return pcm

    flat = take("01-flat", "flat", 4)
    native = take("02-original", "original", 4)
    require(energy(native, .2, .4) > energy(native, 2.5, 2.7) and
            max(abs(x) for x, in struct.iter_unpack(">h", native[409600:])) <= 4 and any(flat[409600:]), "Env1 tail")
    steady = take("03-fast-attack", "steady")
    slow = take("04-slow-attack", "slow-attack")
    require(energy(slow, 0, .3) < .1*energy(steady, 0, .3) and
            .995 < energy(slow, 1.3, 2)/energy(steady, 1.3, 2) < 1.005, "Attack")
    fast = take("05-fast-decay", "fast-decay")
    slow = take("06-slow-decay", "slow-decay")
    require(energy(slow, .25, .6) > 2*energy(fast, .25, .6), "Decay")
    low = take("07-low-sustain", "low-sustain")
    high = take("08-high-sustain", "high-sustain")
    require(energy(high, .5, 2) > 8*energy(low, .5, 2), "Sustain")
    short = take("09-short-release", "steady", stop=1, stopMode="release")
    long = take("10-long-decay", "steady", stop=1, stopMode="decay", decayIndex=210)
    require(short[:128000] == long[:128000] and not any(short[134400:]) and
            any(long[134400:200000]) and not any(long[230400:]), "Stop modes")
    print("[PASS] Original envelope, attack, decay, hold and stop pairs")
    upper = take("11-octave", "steady", note="C5")
    # At twice the playback rate the same filtered waveform occurs in half the time.
    a = [v for v, _ in struct.iter_unpack(">hh", steady)][3200:28800:2]
    b = [v for v, _ in struct.iter_unpack(">hh", upper)][1600:14400]
    correlation = sum(x*y for x,y in zip(a,b))/(sum(x*x for x in a)*sum(y*y for y in b))**.5
    require(correlation > .98, f"Octave correlation {correlation}")
    for name, third in (("12-major", "E4"), ("13-minor", "Eb4")):
        chord = [dict(tone, note=n, volume=.25, stop=1.3) for n in ("C4", third, "G4")]
        mixed = timeline.render(runner, [], dict(duration=2, voices=chord))
        solos = [timeline.render(runner, [], dict(duration=2, voices=[event])) for event in chord]
        require(all(m == x+y+z for (m,), (x,), (y,), (z,) in zip(
            *(struct.iter_unpack(">h", pcm) for pcm in [mixed]+solos))), "Chord mix")
        save(name, mixed)
    demo = json.loads(Path("tests/timelines/ocarina.json").read_text())
    overlap = timeline.render(runner, [], demo)
    require(any(overlap[260000:]) and not any(overlap[-32000:]), "Overlap tail")
    save("14-overlap", overlap)
    print("[PASS] Octave, major and minor chord sums, overlapping tails")
    notes = ("C4", "D4", "E4", "F4", "G4", "A4", "B4", "C5")
    events = [dict(tone, note=n, start=i*.4, stop=i*.4+.26, stopMode="release")
              for i, n in enumerate(notes)]
    scale = timeline.render(runner, [], dict(duration=3.2, voices=events))
    crossings = []
    for i in range(len(notes)):
        section = scale[i*51200+12800:i*51200+30720]
        left = [x for x, _ in struct.iter_unpack(">hh", section)]
        crossings.append(sum(a < 0 <= b for a, b in zip(left, left[1:])))
    require(all(a < b for a, b in zip(crossings, crossings[1:])), "Non-ascending scale")
    save("15-scale", scale)
    print("[PASS] Ascending scale")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--test", action="store_true")
    parser.add_argument("--font", type=int, default=0, choices=[0])
    parser.add_argument("--instrument", type=int, default=52)
    parser.add_argument("--note", default="C4")
    parser.add_argument("--duration", type=float, default=4)
    parser.add_argument("--envelope", default="original")
    parser.add_argument("--pitch", type=float, default=1)
    parser.add_argument("--volume", type=float, default=1)
    parser.add_argument("--pan", type=int, default=64)
    args = parser.parse_args()
    runner = run_task.prepare_runner(True)
    if args.test:
        return suite(runner)
    item = vars(args).copy()
    duration = item.pop("duration")
    del item["font"], item["test"]
    pcm = timeline.render(runner, [], dict(duration=duration, voices=[item]))
    save(f"SF0_INST_{args.instrument}-{args.note}", pcm)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, TypeError, OverflowError, OSError, subprocess.SubprocessError, wave.Error) as error:
        sys.exit(f"Instrument failed: {error}")
