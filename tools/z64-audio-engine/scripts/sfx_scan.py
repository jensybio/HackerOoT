"""Probe trusted Sequence 0 IDs in separate, bounded native processes."""
import csv
import struct
import subprocess
import tempfile
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path

import assets
import decode
import layered
import run_task
import timeline
from elf_reader import Object, require
from sfx_catalog import catalog


@lru_cache(None)
def effects(font):
    sf = Object(assets.local(f"soundfonts/Soundfont_{font}.o").read_bytes())
    bank = Object(assets.local("samplebanks/SampleBank_0.o").read_bytes())
    data, targets = sf.relocate(bank)
    base, length = sf.absolute[f"SF{font}_SFX_LIST"]
    return [assets.read_effect(data, targets, bank.payload, i, True)
            for i in range(base, base + length, 8)]


@lru_cache(None)
def drum(index):
    sf = Object(assets.local("soundfonts/Soundfont_0.o").read_bytes())
    bank = Object(assets.local("samplebanks/SampleBank_0.o").read_bytes())
    data, targets = sf.relocate(bank)
    base, length = sf.absolute["SF0_DRUMS_PTR_LIST"]
    require(length == 16 and 0 <= index < 4, "Unknown drum")
    pos = base + 4 * index
    addr, = struct.unpack_from(">I", data, pos)
    require(sf.absolute[targets[pos]] == (addr, 16), "Invalid drum")
    decay, pan = data[addr:addr+2]
    offset, size = sf.absolute[targets[addr+12]]
    require(0 < size <= 32 and size % 4 == 0 and pan < 128, "Invalid drum envelope or pan")
    points = list(struct.iter_unpack(">hh", data[offset:offset+size]))
    sample = assets.read_effect(data, targets, bank.payload, addr + 4, True)
    # Drums have no key split. Reuse the low boundary byte for drum pan.
    return [(192 + index, dict(lo=pan, hi=127, points=points, decay=decay), 1, sample)]


def lookup(ident, font, kind, index):
    require(font == int(ident >> 12 == 3), "Alternate font")
    if kind == 0:
        table = layered.instruments.catalog(font, True)
        require(index < len(table) and table[index], "Empty instrument")
        entries = list(layered.zones(font, [index]))
        require(all("parts" in s for _, _, _, s in entries), "Unsupported codec")
        return entries
    if kind == 2 and not font:
        return drum(index)
    require(kind == 1, "Unsupported drum")
    table = effects(font)
    require(index < len(table) and table[index], "Empty effect")
    # Effects use the sequence ADSR. The private packet still needs a terminator.
    return [(256 + index, dict(lo=0, hi=127, points=[(-1, 0)], decay=0), 1, table[index])]


def probe(runner, ident, seed=0x12345678, tasks=120):
    entries = []
    with tempfile.TemporaryDirectory(dir=decode.BUILD) as tmp:
        source, result = Path(tmp) / "sequence", Path(tmp) / "pcm"
        while True:
            source.write_bytes(layered.pack(ident, entries, tasks, seed))
            proc = run_task.execute(*runner, source, result, stdout=-1, stderr=-1, timeout=30)
            lines = proc.stdout.decode().splitlines()
            if proc.returncode != 42:
                break
            kind, *args = lines[-1].split(",")
            require(kind == "need", "Bad asset request")
            extra = lookup(ident, *map(int, args))
            require(not any(e[0] == extra[0][0] for e in entries), "Repeated request")
            entries.extend(extra)
        for line in lines:
            if line.startswith("unsupported,"):
                raise ValueError(line.split(",", 1)[1])
        require(proc.returncode == 0, proc.stderr.decode().split(" at tick")[0].strip()[:90]
                or f"Runner exit {proc.returncode}")
        pcm = result.read_bytes()
    require(len(pcm) == tasks*544*4, "Incomplete PCM")
    if not any(pcm):
        if ident in (0x38FE, 0x6840, 0x6841, 0x6842) and not any(
                line.startswith("source,") for line in lines):
            raise ValueError("Empty channel")
        if tasks == 120:
            return probe(runner, ident, seed, 705)
        raise ValueError("Silent after extended probe")
    labels = {(i, part): s["sample"] for i, _, part, s in entries}
    for wave in range(8):
        labels[128 + wave, 1] = f"wave-{wave}"
    rows = []
    for line in lines:
        if line.startswith("source,"):
            tick, slot, inst, split, part, gain = map(int, line.split(",")[1:])
            rows.append((tick, slot, inst, part, gain, labels[inst, part]))
    require(rows, "No sources")
    return pcm, rows


def scan(runner, ident):
    try:
        pcm, rows = probe(runner, ident)
        return ("tail" if any(pcm[-32000:]) else "rendered", "", sorted({r[-1] for r in rows}))
    except (ValueError, subprocess.TimeoutExpired) as exc:
        reason = "Timeout" if isinstance(exc, subprocess.TimeoutExpired) else str(exc)
        return ("empty" if reason in ("Empty channel", "Empty effect") else "blocked"), reason, []


DEMOS = {
    0x0800: "01-walk-ground", 0x0810: "02-jump-ground",
    0x0808: "03-walk-grass", 0x0806: "04-walk-water",
    0x2803: "05-horse-walk", 0x2804: "06-horse-run",
}


def render(runner, ident, name, seed=0x12345678):
    pcm, rows = probe(runner, ident, seed)
    if any(pcm[-32000:]):
        print(f"Warning: {name} has audio near the end of the {len(pcm)/128000:.2f} s preview")
    timeline.save(name, pcm)
    with (timeline.OUTPUT / (name + ".csv")).open("w", newline="") as out:
        writer = csv.writer(out)
        writer.writerow(["step", "voice", "source_id", "zone", "gain", "sample", "id", "font"])
        writer.writerows((*row, f"0x{ident:04X}", int(ident >> 12 == 3)) for row in rows)
    return {r[-1] for r in rows}


def demos(runner):
    timeline.OUTPUT = decode.BUILD / "rendered" / "coverage"
    sources = {i: render(runner, i, name) for i, name in DEMOS.items()}
    for a, b in [(0x0800, 0x0810), (0x0808, 0x0806), (0x2803, 0x2804)]:
        require((sources[a] & sources[b]) - {"synthetic"}, "Missing shared sample")
    require(sources[0x0800] < sources[0x0810], "Missing jump layers")
    print("[PASS] Three shared sample pairs")


def report(names, results):
    folder = decode.BUILD / "coverage"
    folder.mkdir(exist_ok=True)
    counts, reasons = Counter(), Counter()
    links = {}
    with (folder / "coverage.csv").open("w", newline="") as out:
        writer = csv.writer(out)
        writer.writerow(["id", "name", "status", "reason", "sources"])
        for ident, (status, reason, samples) in zip(names, results):
            counts[status] += 1
            if reason:
                reasons[reason] += 1
            key = f"0x{ident:04X}"
            writer.writerow([key, names[ident], status, reason, "|".join(samples)])
            for sample in samples:
                if not sample.startswith("wave-"):
                    links.setdefault(sample, []).append((key, names[ident], status))
            if sum(counts.values()) % 100 == 0:
                print(f"{sum(counts.values())}/{len(names)}", flush=True)
    require(sum(counts.values()) == len(names), "Incomplete scan")
    with (folder / "shared-with.csv").open("w", newline="") as out:
        writer = csv.writer(out)
        writer.writerow(["sample", "id_count", "id", "name", "status"])
        for sample, users in sorted(links.items()):
            writer.writerows((sample, len(users), *user) for user in users)
    print(dict(counts), dict(reasons))
    print(len(links), "samples,", sum(len(v) > 1 for v in links.values()), "shared")
    return links


if __name__ == "__main__":
    names = catalog()
    runner = run_task.prepare_runner("seq0")
    with ThreadPoolExecutor(max_workers=5) as pool:
        report(names, pool.map(lambda i: scan(runner, i), names))
