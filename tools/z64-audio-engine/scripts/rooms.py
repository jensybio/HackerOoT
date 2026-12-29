"""Compare centered SFX across full-rate two-bus reverb settings."""
from concurrent.futures import ThreadPoolExecutor

import reverb
import run_task
import sfx_scan
import timeline
from elf_reader import require

# Nominal SFX delay in ms. Identical settings are tested without duplicate files.
DELAYS = {0: 64, 1: 96, 2: 112, 3: 128, 4: 128, 5: 96, 6: 96, 8: 64}
ALIASES = {10: 1, 13: 0, 15: 0, 17: 2}


def compare(runner, ident, name):
    stop = 1.5 if ident == 0x2857 else None

    def take(spec, mix):
        pcm, rows, _, last, when = sfx_scan.playback(runner, ident, stop=stop, mix=mix, echo=96, spec=spec)
        if mix != "dry":
            require({r[6:] for r in rows} == {(1, 96)}, name + " unexpected bus/send")
        require(not any(pcm[-544*4:]), name + " nonzero ending")
        if stop:
            require(when and last > when, name + " lost release")
        return pcm

    dry = take(0, "dry")
    timeline.save(name + "-dry", dry)
    start = next(i // 4 for i, b in enumerate(dry) if b)
    end = (len(dry.rstrip(bytes(1))) + 3) & ~3
    renders = {}
    for spec, delay in DELAYS.items():
        label = f"{name}-spec-{spec:02}"
        full = take(spec, "full")
        wet = take(spec, "wet")
        require(any(wet) and len(wet) == len(full), label + " missing return")
        reflection = next(i // 4 for i, b in enumerate(wet) if b)
        require(abs(reflection - start - delay * 32) <= 32, label + " unexpected delay")
        require(full[:reflection*4] == dry[:reflection*4], label + " changed attack")
        require(any(wet[end:]) and wet[end:] == full[end:], label + " altered tail")
        timeline.save(label + "-full", full)
        if ident == 0x6880:
            timeline.save(label + "-wet", wet)
        renders[spec] = full
    require(len(set(renders.values())) == len(DELAYS), name + " duplicate models")
    if ident == 0x6880:
        for spec, original in ALIASES.items():
            require(take(spec, "full") == renders[original], f"Spec {spec} mismatch")
    print("[PASS]", name, "eight room models", flush=True)


if __name__ == "__main__":
    require(set(DELAYS) | set(ALIASES) == set(sfx_scan.SPECS) - {7, 9, 11, 12, 14, 16}, "Incomplete spec coverage")
    timeline.OUTPUT = run_task.rsp.BUILD / "rendered" / "rooms"
    runner = run_task.prepare_runner("seq0")
    with ThreadPoolExecutor(3) as pool:
        list(pool.map(lambda case: compare(runner, *case), reverb.CASES[:5]))
