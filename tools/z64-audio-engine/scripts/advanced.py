"""Half-rate feedback and single-bus routing checks with listening examples."""
from concurrent.futures import ThreadPoolExecutor

import run_task
import sfx_scan
import specs
import timeline
from elf_reader import require

CASES = ((0x6880, "01-hello"), (0x688A, "02-giggle"), (0x1801, "03-sword"),
         (0x3900, "04-dead-hand"), (0x5803, "05-warp-in"), (0x5804, "06-warp-out"))
EXTRA = {7: 40, 9: 15, 14: 0}


def check(runner, ident, name):
    bus = int(ident not in (0x5803, 0x5804))

    def take(spec, mix="full", echo=48, save=True):
        pcm, rows, _, _, stop = sfx_scan.playback(runner, ident, mix=mix, echo=echo, spec=spec)
        if mix != "dry":
            level = min(127, echo + EXTRA.get(spec, 0))
            require({r[6:] for r in rows} == {(bus, level)}, name + " wrong send")
        require(not stop and not any(pcm[-544*4:]), name + " incomplete tail")
        if save:
            timeline.save(f"{name}-spec-{spec:02}-{mix}-{echo:03}", pcm)
        return pcm

    dry = take(0, "dry")
    if bus:
        full = take(14)
        wet = take(14, "wet")
        start = next(i // 4 for i, b in enumerate(dry) if b)
        onset = next(i // 4 for i, b in enumerate(wet) if b)
        require(abs(onset - start - 5120) <= 32, name + " unexpected reflection")
        require(full[:4*onset] == dry[:4*onset], name + " altered attack")
        require(any(wet[len(dry):]) and wet[len(dry):] == full[len(dry):], name + " tail mismatch")
        if ident == 0x6880:
            take(4)
            for spec in (7, 9):
                require(take(spec) != full, "Missing extra send")
                require(take(spec, echo=48-EXTRA[spec], save=False) == full, "Matched sends differ")
            require(take(7, echo=96, save=False) == take(14, echo=127, save=False), "Send clamp")
            for spec in (11, 12):
                require(take(spec) == dry and not any(take(spec, "wet", save=False)), "Bus 1 rerouted")
    else:
        full = take(11)
        wet = take(11, "wet")
        require(any(wet) and full != dry and take(12) == full, name + " bus 0 mismatch")
        require(take(12, "wet", save=False) == wet, name + " wet mismatch")
    print("[PASS]", name, "bus", bus, flush=True)


if __name__ == "__main__":
    for i, label in specs.NAMES.items():
        require(specs.resolve(label) == specs.resolve(str(i)) == i, "Spec lookup mismatch")
    timeline.OUTPUT = run_task.rsp.BUILD / "rendered" / "advanced"
    runner = run_task.prepare_runner("seq0")
    with ThreadPoolExecutor(3) as pool:
        list(pool.map(lambda case: check(runner, *case), CASES))
