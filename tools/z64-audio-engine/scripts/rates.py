"""Render matched SFX pairs and inspect the original resampling ceiling."""
import csv
import wave
from concurrent.futures import ThreadPoolExecutor

import run_task
import sfx_scan
import specs
import timeline
from elf_reader import require

CASES = ((0x6880, "01-hello"), (0x688A, "02-giggle"), (0x1801, "03-sword"),
         (0x3900, "04-dead-hand"), (0x4809, "05-cursor"), (0x480B, "06-hp-recover"),
         (0x5803, "07-warp-in"), (0x2857, "08-wind-trap"), (0x481D, "09-demo-cut"))


def check(runner, ident, name):
    results = []
    for spec in (0, 16):
        rate, frames = specs.timing(spec)
        stop = 1.5 if ident == 0x2857 else None
        trace = []
        dry, _, _, last, when = sfx_scan.playback(runner, ident, spec=spec, stop=stop, trace=trace)
        events = [line.split(",") for line in trace]
        split = {(r[1], r[2]): int(r[4]) for r in events if r[0] == "source"}
        speeds = [int(r[4]) * (1 + split[r[1], r[2]]) / 32768 for r in events if r[0] == "voice"]
        clamps = [float(r[1]) for r in events if r[0] == "clamp"]
        require(max(speeds) <= 65535 / 16384, name + " invalid fixed point rate")
        if stop:
            require(abs(when - stop) < 0.02 and last > when, name + " bad stop or release")
        if stop and spec == 16:
            require(clamps and max(clamps) > 5 and max(speeds) == 65535 / 16384,
                    "Wind Trap must hit the original two-part limit")
        else:
            require(not clamps, name + " unexpected clamp")

        def save(mix, pcm):
            label = f"{name}-{mix}-{rate}"
            require(not any(pcm[-frames*4:]), label + " truncated ending")
            timeline.save(label, pcm, rate)
            with wave.open(str(timeline.OUTPUT / (label + ".wav")), "rb") as wav:
                require(wav.getparams()[:4] == (2, 2, rate, len(pcm)//4), label + " invalid WAV")

        save("dry", dry)
        if ident in (0x6880, 0x3900, 0x481D):
            full = sfx_scan.playback(runner, ident, mix="full", echo=96, spec=spec)[0]
            wet = sfx_scan.playback(runner, ident, mix="wet", echo=96, spec=spec)[0]
            onset = next(i//4 for i, b in enumerate(wet) if b)
            start = next(i//4 for i, b in enumerate(dry) if b)
            require(abs(onset-start-2048) <= 8 and full[:4*onset] == dry[:4*onset],
                    name + " unexpected first return")
            require(any(wet[len(dry):]) and full[len(dry):] == wet[len(dry):], name + " tail")
            save("full", full)
            save("wet", wet)
        results.append((name, spec, rate, last, when, max(speeds), len(clamps), max(clamps, default="")))
    require(abs(results[0][3] - results[1][3]) < 0.08, name + " duration drift")
    if ident == 0x6880:
        require(abs(results[0][5]*32000 - results[1][5]*22050) < 1, "Hello pitch compensation")
    print("[PASS]", name, "32000 / 22050 Hz", flush=True)
    return results


if __name__ == "__main__":
    timeline.OUTPUT = run_task.rsp.BUILD / "rendered" / "rates"
    runner = run_task.prepare_runner("seq0")
    with ThreadPoolExecutor(3) as pool:
        pairs = list(pool.map(lambda case: check(runner, *case), CASES))
    with (timeline.OUTPUT / "rates.csv").open("w", newline="") as out:
        writer = csv.writer(out)
        writer.writerow(["case", "spec", "hz", "last_seconds", "stop_seconds", "peak_rate",
                         "clamp_count", "peak_clamped_input"])
        for pair in pairs:
            writer.writerows(pair)
