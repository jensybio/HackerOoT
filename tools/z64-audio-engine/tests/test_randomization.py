"""Original random sequence branches, seeded repeatability and sustained tails."""
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import decode
from elf_reader import require
import playback
import run_task
import sfx_scan


def sample(index):
    return f"SampleBank_0_SAMPLE_0_{index}_Off"


def note_events(trace):
    for line in trace:
        if line.startswith("op,"):
            tick, kind, _, op, channel, layer = map(int, line.split(",")[1:])
            if kind == 2 and op < 0xc0:
                yield tick, op & 0x3f


def main():
    runner = run_task.prepare_runner("seq0")
    for ident, indices in ((0x6800, range(126, 130)), (0x6801, (132, 133)),
                           (0x6820, range(168, 172)), (0x6821, (174, 175))):
        variants = set()
        for seed in range(1, 17):
            _, rows, finished, _ = sfx_scan.probe(runner, ident, seed)
            require(finished, "Sword voice did not finish")
            variants.update(r[5] for r in rows)
        require(variants == {sample(i) for i in indices}, f"{ident:#06x} missing variants: {variants}")
        print(f"[PASS] {ident:#06x}: {len(variants)} sample variants over 16 seeds", flush=True)

    pitches = set()
    for seed in range(1, 17):
        trace = []
        _, rows, finished, _ = sfx_scan.probe(runner, 0x0800, seed, trace=trace)
        require(finished and {r[5] for r in rows} == {sample(20)}, "Footstep source mismatch")
        pitches.add(next(int(line.split(",")[4]) for line in trace if line.startswith("voice,")))
    require(len(pitches) >= 5, "Footstep resampling rate did not vary")
    print(f"[PASS] Ground footstep: {len(pitches)} resampling rates, same source", flush=True)

    for ident in (0x389A, 0x3943, 0x3963, 0x0868):
        trace = []
        pcm, _, sources, _, _ = sfx_scan.playback(runner, ident, stop=2, trace=trace)
        notes = list(note_events(trace))
        ticks = sorted({t for t, _ in notes})
        intervals = {b-a for a,b in zip(ticks, ticks[1:])}
        require(sources == [sample(258)] and len({p for _,p in notes}) >= 3
                and len(intervals) >= 3, f"{ident:#06x} spark variation missing")
        alternate = sfx_scan.playback(runner, ident, seed=2, stop=2)[0]
        require(pcm != alternate, "Different seed did not affect PCM")
        print(f"[PASS] {ident:#06x}: {len(notes)} note events, {len(intervals)} intervals", flush=True)

    engine = playback.Engine()
    for ident, settings in ((0x6800, dict(mix="dry", seed=1)),
                            (0x389A, dict(mix="dry", seed=2, stop=2)),
                            (0x389A, dict(mix="full", seed=0x12345678, stop=2, spec=4, echo=96))):
        ref = decode.little_endian(sfx_scan.playback(runner, ident, **settings)[0])
        for live in (False, True, True):
            with engine.stream(ident, **settings, live=live) as stream:
                pcm = b"".join(stream)
            require(pcm == ref, "Seeded PCM differs from reference")
        print(f"[PASS] {ident:#06x}: fixed seed byte-identical across runners, {len(ref)/128000:.3f}s", flush=True)


if __name__ == "__main__":
    main()
