"""Schedule independent font-zero voices on the NTSC synthesis clock."""
import argparse
import hashlib
import json
import math
from pathlib import Path
import struct
import subprocess
import sys
import wave

import assets
import instruments
import expression
import decode
from elf_reader import require
import run_task
import voice

OUTPUT = decode.BUILD / "rendered" / "timeline"
ENVELOPES = ("flat", "default", "attack")


def number(x):
    require(type(x) in (float, int) and math.isfinite(x), "Expected finite number")
    return x


def frame(tick):
    return 544 * (tick // 3) + (0, 176, 360)[tick % 3]


def schedule(when, length):
    require(0 <= number(when) < length / 32000, "Event outside timeline")
    tick = 0
    while frame(tick) < when * 32000:
        tick += 1
    require(frame(tick) < length, "Event rounds past end")
    return tick


def render(runner, effects, doc, tap=False, trace=None):
    require(isinstance(doc, dict) and set(doc) == {"duration", "voices"}, "Expected duration and voices")
    length = round(number(doc["duration"]) * 32000)
    events = doc["voices"]
    require(0 < length <= 384000 and isinstance(events, list) and 1 <= len(events) <= 256,
            "Expected up to 12 seconds and 1..256 events")
    entries = []
    samples = []
    for event_id, item in enumerate(events):
        require(isinstance(item, dict) and set(item) <= {
            "expression", "instrument", "note", "decayIndex", "effect", "start", "stop", "pitch", "pan", "volume", "loop", "envelope", "stopMode"
        }, "Unknown voice field")
        instrument = "instrument" in item
        if instrument:
            require("effect" not in item, "Choose instrument or effect")
            name, effect, envelope, extra = instruments.parameters(item)
        else:
            require("note" not in item and "decayIndex" not in item, "Instrument fields on effect")
            index = item["effect"]
            require(type(index) is int and 0 <= index < len(effects), "Invalid effect")
            name, effect = effects[index]
            require(effect, "Empty effect")
            envelope = ENVELOPES.index(item.get("envelope", "default"))
            extra = struct.pack("<II32x", 0, 240)
        looping = item.get("loop", instrument and bool(effect["count"]))
        require(type(looping) is bool and (not looping or effect["count"] == 0xffffffff),
                "Loop needs a sample with infinite loop metadata")
        start = schedule(item.get("start", 0), length)
        stop = schedule(item["stop"], length) if "stop" in item else 0xffffffff
        mode = ("release", "decay").index(item.get("stopMode", "decay" if instrument else "release"))
        require(start < stop and (stop == 0xffffffff or envelope), "Invalid stop or flat envelope")
        pan = item.get("pan", 64)
        require(type(pan) is int, "Pan must be an integer")
        header, data = voice.payload(effect, number(item.get("pitch", 1)), number(item.get("volume", 1)), pan, instrument)
        samples.append(effect["sample"])
        controls = expression.pack(item, event_id, start, length, schedule)
        entries.append((start, struct.pack("<II", start, stop) + header +
                        struct.pack("<4I", effect["start"], looping, envelope, mode) + extra + controls + data))
        print(name, "start", frame(start)/32000, "stop", frame(stop)/32000 if stop != 0xffffffff else "-")
    packet = struct.pack("<3I", length, len(entries), int(tap) | 2 | (4 if trace is not None else 0))
    raw = bytearray() if trace is not None else None
    pcm = voice.execute(runner, packet + b"".join(x[1] for x in sorted(entries, key=lambda x: x[0])), raw)
    if trace is not None:
        trace.extend(expression.rows(raw, events, samples))
    require(len(pcm) == (length*5//4 if tap else length*4), "Incorrect render length")
    return pcm


def save(name, pcm, rate=32000):
    OUTPUT.mkdir(parents=True, exist_ok=True)
    path = OUTPUT / (name + ".wav")
    with wave.open(str(path), "wb") as out:
        out.setparams((2, 2, rate, 0, "NONE", ""))
        out.writeframes(decode.little_endian(pcm))
    print(path, hashlib.sha256(pcm).hexdigest(), flush=True)


def suite(runner, effects):
    def take(name, duration, *events):
        pcm = render(runner, effects, dict(duration=duration, voices=list(events)))
        require(any(pcm), "Silent take " + name)
        save(name, pcm)
        return pcm

    def power(pcm):
        return sum(x*x for x, in struct.iter_unpack(">h", pcm))

    hello = dict(effect=136)
    flat = dict(hello, envelope="flat")
    raw = take("hello-original", 0.30025, flat)
    require(hashlib.sha256(raw).hexdigest() ==
            "baf454ba698084c790145f7d429afa7023e375bf093ffd7796d3e66396b9f70c", "Changed flat voice")
    default = take("hello-adsr", 0.30025, hello)
    require(.90 < power(default)/power(raw) < .92, "Default ADSR level")
    attack = take("sigh-attack", 1.1, dict(effect=137, envelope="attack"))
    plain = render(runner, effects, dict(duration=1.1, voices=[dict(effect=137)]))
    require(power(attack[:12800]) < .2 * power(plain[:12800]) and
            .998 < power(attack[45000:])/power(plain[45000:]) < 1.002, "Attack ramp")
    giggle = dict(effect=146, stop=.34)
    fast = take("giggle-release", .75, giggle)
    slow = take("giggle-decay", .75, dict(giggle, stopMode="decay"))
    require(fast[:43520] == slow[:43520] and not any(fast[48000:]) and
            any(slow[48000:64000]) and not any(slow[70000:]), "Release or decay")
    print("[PASS] ADSR, attack, release and decay")

    effect = effects[67][1]
    b, k, loop = effect["parts"]
    source = assets.local("samples/SampleBank_0/Sample201.aifc")
    if source.is_file():
        ref = assets.reference(source.read_bytes())
        require(ref["sample"] == b and ref["book"] == k and ref["loop"] == loop[:12]+loop[16:],
                "Sample201 AIFC mismatch")
    original = decode.reference(b, k)
    require(original[33728:33760] == loop[16:], "Loop predictor state")
    repeat = dict(effect=67, loop=True)
    observed = render(runner, effects, dict(duration=6, voices=[repeat]), tap=True)
    expected = (original[:94270] + original[33730:94270]*3)[:240000]
    require(observed == expected, "Unexpected loop PCM before resampling")
    continuous = take("sample201-loop", 6, repeat)
    stopped = take("sample201-stop", 3, dict(repeat, stop=2.55, stopMode="decay"))
    require(stopped[:326400] == continuous[:326400] and not any(stopped[-16000:]), "Loop stop")
    print("[PASS] 120000 source frames and three loop transitions")

    take("duet", .75, dict(hello, pitch=.75, volume=.45), dict(hello, pitch=1.25, volume=.45))
    west = dict(hello, pan=0)
    east = dict(effect=146, start=.17, pan=127)
    stereo = take("stereo-dialogue", 1.3, west, east)
    for event, src in ((west, 0), (east, 2)):
        solo = render(runner, effects, dict(duration=1.3, voices=[event]))
        require(all(stereo[i::4] == solo[i::4] for i in (src, src+1)), "Channel contamination")
    reuse = take("voice-reuse", 1, hello, dict(hello, start=.51))
    require(reuse[:len(default)] == default == reuse[65280:65280+len(default)], "Slot reset")
    loud = render(runner, effects, dict(duration=.30025, voices=[flat]*8))
    def clamp(x):
        return min(32767, max(-32768, x))
    require(all(y == clamp(x*8) for (x,), (y,) in zip(struct.iter_unpack(">h", raw),
            struct.iter_unpack(">h", loud))), "Eight-voice saturation")
    # Interleave two different ADPCM books with a repeated first voice.
    other = dict(effect=146, envelope="flat")
    both = render(runner, effects, dict(duration=.30025, voices=[flat, other, flat]))
    single = render(runner, effects, dict(duration=.30025, voices=[other]))
    require(all(c == clamp(clamp(a+b)+a) for (a,), (b,), (c,) in zip(
        *(struct.iter_unpack(">h", x) for x in (raw, single, both)))), "Book switch or mix order")
    print("[PASS] Independent channels, slot reuse and eight-voice saturation")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--test", action="store_true")
    parser.add_argument("file", type=Path, nargs="?", default=Path("tests/timelines/voice-demo.json"))
    parser.add_argument("--trace", action="store_true")
    args = parser.parse_args()
    effects = assets.load()
    runner = run_task.prepare_runner(True)
    if args.test:
        suite(runner, effects)
    trace = [] if args.trace else None
    save(args.file.stem, render(runner, effects, json.loads(args.file.read_text()), trace=trace))
    if trace is not None:
        expression.save(OUTPUT / (args.file.stem + ".csv"), trace)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, TypeError, OverflowError, OSError, subprocess.SubprocessError, wave.Error) as error:
        sys.exit(f"Timeline failed: {error}")
