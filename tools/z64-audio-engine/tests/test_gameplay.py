"""Gameplay caller presets: cadence, speed parameters, release and stream parity."""
from pathlib import Path
import math
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import decode
import gameplay
import playback
import run_task
import sfx_scan
import specs
from elf_reader import require

# First contact is time zero (request task 4); subsequent contacts use
# the reviewed steady-state phase/animation cycles, not a PCM loop.
FIRST_TICKS = {
    "child-walk": [0, 7, 14, 22, 29, 37],
    "child-run": [0, 5, 10, 15, 20, 25, 30],
    "adult-walk": [0, 8, 17, 26, 35],
    "adult-run": [0, 4, 9, 14, 19, 24],
    "horse-walk": [0, 7, 17, 24, 34],
    "horse-trot": [0, 18, 36],
    "horse-gallop": [0, 11, 22, 33],
    "foal-walk": [0, 12, 24, 36],
    "foal-trot": [0, 15, 30],
    "foal-gallop": [0, 14, 28],
    "dodongo-walk": [0, 17, 36],
}
FOOT_PARAMS = {"child-walk": (966, 850, 533), "child-run": (1083, 981, 942),
               "adult-walk": (966, 850, 533), "adult-run": (1100, 1000, 1000)}


def collect(engine, ident, release_at=None, **args):
    with engine.stream(ident, live=True, **args) as stream:
        blocks = []
        for i, block in enumerate(stream, 1):
            blocks.append(block)
            if i == release_at:
                stream.release()
    return b"".join(blocks), stream


def main():
    engine = playback.Engine()
    reference = run_task.prepare_runner("seq0")
    for preset, (profile, label, duration, ids) in gameplay.PRESETS.items():
        ident = min(ids)
        args = dict(preset=preset, mix="dry")
        if profile:
            args["stop"] = 2
        trace = []
        pcm, _, sources, _, when = sfx_scan.playback(reference, ident, trace=trace, **args)
        rate, frames = specs.timing(0)
        boundary = gameplay.task_stop(args.get("stop"), duration, rate, frames)
        require(f"stop,{boundary}" in trace and when, "Missing preset stop")
        if profile:
            events = [tuple(map(int, x.split(",")[1:])) for x in trace if x.startswith("event,")]
            primary = ident + (0x80 if profile in (3, 4) else 0)
            ticks = [tick for _, tick, event_id, _, _ in events if event_id == primary]
            require(ticks[:len(FIRST_TICKS[preset])] == FIRST_TICKS[preset], f"{preset}: incorrect contacts {ticks}")
            for task, tick, event_id, freq, vol in events:
                require(task == 4 + math.ceil(tick * rate / (20 * frames)) and task < boundary,
                        "Event clock or release boundary")
                if profile <= 4:
                    target_freq, target_vol, gear_vol = FOOT_PARAMS[preset]
                    gear = 0x0867 if profile >= 3 else 0x0866
                    require(event_id in (primary, gear), "Unexpected footstep layer")
                    require(abs(freq-target_freq) <= 1 and abs(vol-(target_vol if event_id == primary else gear_vol)) <= 1,
                            "Incorrect footstep pitch/volume")
            if profile <= 4:
                require(any(e[2] != primary for e in events), "Missing seeded gear layer")
        else:
            explicit = boundary * frames / rate
            require(pcm == sfx_scan.playback(reference, ident, stop=explicit, mix="dry")[0],
                    "Held preset differs from explicit native release")
        data, stream = collect(engine, ident, **args)
        require(data == decode.little_endian(pcm) and list(stream.sources) == sources,
                "Live preset PCM/source mismatch")
        with engine.stream(ident, **args) as finite:
            require(b"".join(finite) == data, "Finite preset PCM mismatch")
        require(stream.scheduled_stop == when, "Live stop mismatch")
        print(f"[PASS] {label}: native contacts/release, byte-identical finite/live PCM", flush=True)

    for ident in sorted(gameplay.FOOTSTEPS):
        for preset in FOOT_PARAMS:
            data, stream = collect(engine, ident, preset=preset, mix="dry", stop=1.5)
            require(any(data) and stream.sources, f"Missing {ident:#06x} {preset}")
    print("[PASS] 44 surface/age/speed combinations", flush=True)

    # Release in a quiet gap, after asset discovery, at the lo-fi sample rate.
    args = dict(preset="horse-trot", spec=16, echo=96, mix="full")
    data, stream = collect(engine, 0x2804, release_at=25, **args)
    time = 26 * stream.frames / stream.rate
    ref = sfx_scan.playback(reference, 0x2804, stop=time, **args)[0]
    require(data == decode.little_endian(ref), "Dynamic release/lo-fi parity")
    print("[PASS] Dynamic release between contacts at 22050 Hz", flush=True)

    # Beyond the finite preview limit; stream retains only bounded diagnostics.
    with engine.stream(0x0800, preset="adult-run", mix="dry", live=True) as stream:
        signal = False
        for i, block in enumerate(stream, 1):
            if i * stream.frames >= 12 * stream.rate:
                signal |= any(block)
            if i * stream.frames >= 16 * stream.rate:
                stream.release()
        require(signal and stream.scheduled_stop > 15.9 and stream.diagnostic_bytes < 4096,
                "Long rhythm or diagnostic bound")
    print("[PASS] 16-second uninterrupted rhythm with bounded diagnostics", flush=True)
    for ident, preset in [(0x6880, "child-walk"), (0x0800, "unknown")]:
        try:
            engine.stream(ident, preset=preset)
        except ValueError:
            pass
        else:
            raise AssertionError("Invalid preset accepted")


if __name__ == "__main__":
    main()
