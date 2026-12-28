"""One dry voice through native OoT synthesis and recompiled aspMain."""
import argparse
import hashlib
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import wave

import assets
import decode
from elf_reader import require
import run_task


def payload(effect, pitch, volume, pan, instrument=False):
    require(effect, "Empty effect")
    rate = effect["tuning"] * pitch
    require((0 < rate < 64 if instrument else 0.125 <= rate < 2), "Effective rate (tuning times pitch) must be in [0.125, 2)")
    require(0 <= volume <= 1 and 0 <= pan <= 127, "Expected volume 0..1 and pan 0..127")
    sample, book, _ = effect["parts"]
    small = effect.get("small", False)
    stride = 5 if small else 9
    sample = decode.unpad(sample, small)
    require(effect["order"] == 2 and 1 <= effect["predictors"] <= 8, "Unsupported predictor book")
    require(all(x >> 4 <= (14 if small else 12) and x % 16 < effect["predictors"] for x in sample[::stride]), "Bad ADPCM")
    header = struct.pack("<4I2f", len(sample), effect["predictors"], effect["end"], pan, rate, volume)
    return header, sample + book[8:] + effect["parts"][2][16:].ljust(32, b"\0")


def execute(runner, data, trace=None):
    with tempfile.TemporaryDirectory(dir=decode.BUILD) as tmp:
        packet, result = Path(tmp) / "voice", Path(tmp) / "pcm"
        packet.write_bytes(data)
        run_task.execute(*runner, packet, result, check=True, timeout=60)
        if trace is not None:
            trace.extend(result.with_suffix(".trace").read_bytes())
        return result.read_bytes()


def render(runner, effect, pitch, volume, pan):
    require(effect and not effect["count"], "Choose a non-looping effect")
    header, data = payload(effect, pitch, volume, pan)
    pcm = execute(runner, struct.pack("<5I", 0, 1, 0, 0, 0xffffffff) + header + bytes(56) + data)
    require(len(pcm) % 4 == 0 and pcm, "Missing stereo output")
    expected = effect["end"] * 32768 / int(struct.unpack("<f", header[16:20])[0] * 32768)
    require(expected - 0.01 <= len(pcm)/4 < expected + 184, "Unexpected voice duration")
    print(f"PCM16BE {hashlib.sha256(pcm).hexdigest()}", flush=True)
    return pcm


def save(name, pcm):
    target = decode.BUILD / "rendered" / (name + ".voice.wav")
    target.parent.mkdir(exist_ok=True)
    with wave.open(str(target), "wb") as out:
        out.setparams((2, 2, 32000, 0, "NONE", ""))
        out.writeframes(decode.little_endian(pcm))
    print(target)


def test(runner, effects):
    name, effect = effects[136]
    assets.verify(name, effect)
    base = render(runner, effect, 1, 1, 64)
    require(hashlib.sha256(base).hexdigest() ==
            "baf454ba698084c790145f7d429afa7023e375bf093ffd7796d3e66396b9f70c",
            "HELLO differs from Linux reference. Compare the input bank and PCM digest.")
    require(base == render(runner, effect, 1, 1, 64), "Reset mismatch")
    left, right = zip(*struct.iter_unpack(">hh", base))
    # Three 12 kHz source frames per eight output frames, after filter delay.
    original = struct.unpack(">3552h", decode.reference(*effect["parts"][:2]))
    x, y = left[8::8][:1184], original[::3]
    dot = sum(a * b for a, b in zip(x, y))
    require(dot > 0 and dot**2 > .98 * sum(a*a for a in x) * sum(b*b for b in y),
            "Resampled waveform drift")
    require(not any(left[-64:] + right[-64:]), "Unexpected tail")
    slow = render(runner, effect, .5, 1, 64)
    fast = render(runner, effect, 2, 1, 64)
    require(len(slow) > len(base) > len(fast), "Pitch duration")
    require(not any(render(runner, effect, 1, 0, 64)), "Mute")
    half = render(runner, effect, 1, .5, 64)
    energy = sum(a*a + b*b for a, b in struct.iter_unpack(">hh", half))
    require(.245 < energy / sum(a*a for a in left + right) < .255, "Half gain")
    west = render(runner, effect, 1, 1, 0)
    east = render(runner, effect, 1, 1, 127)
    wl, wr = zip(*struct.iter_unpack(">hh", west))
    el, er = zip(*struct.iter_unpack(">hh", east))
    require(any(wl) and wl == er and not any(wr + el), "Stereo routing")
    for label, other in effects[137:147]:
        print(label, flush=True)
        require(any(render(runner, other, 1, 1, 64)), "Silent voice")
    for label, pcm in [("", base), ("-low", slow), ("-high", fast),
                       ("-left", west), ("-right", east), ("-half", half)]:
        save(name + label, pcm)
    print("[PASS] Native voice, timing, waveform, reset, pitch, volume and stereo")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--font", type=int, choices=[0], default=0)
    parser.add_argument("--effect", type=int, default=136)
    parser.add_argument("--pitch", type=float, default=1)
    parser.add_argument("--volume", type=float, default=1)
    parser.add_argument("--pan", type=int, default=64)
    parser.add_argument("--test", action="store_true")
    args = parser.parse_args()
    effects = assets.load()
    require(0 <= args.effect < len(effects), "Unknown effect")
    name, effect = effects[args.effect]
    runner = run_task.prepare_runner(voice=True)
    if args.test:
        test(runner, effects)
        return
    pcm = render(runner, effect, args.pitch, args.volume, args.pan)
    save(name, pcm)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, OSError, subprocess.SubprocessError, wave.Error) as error:
        sys.exit(f"Voice failed: {error}")
