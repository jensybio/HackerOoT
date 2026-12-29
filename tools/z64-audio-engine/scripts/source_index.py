"""Reviewed Sequence 0 source relationships and direct source auditions."""
import csv
import hashlib
import json
import re
import struct
import subprocess
import threading
import xml.etree.ElementTree as ET
from concurrent.futures import ThreadPoolExecutor
from functools import lru_cache
from pathlib import Path

import assets
import decode
from elf_reader import Object, require
import instruments
import run_task
import sequence_zero
import sfx_scan
import wave_demo

INDEX = decode.BUILD / "coverage" / "source-index.json"
# These are note/effect selector tables, not volume tables. Labels are resolved
# using the *built* object's symbols (HoB moves some vanilla addresses).
VOICE_ARRAYS = {
    0x6800: ("616D", 4), 0x6801: ("6197", 2), 0x6802: ("61BD", 2),
    0x6803: ("61D1", 2), 0x6804: ("61E6", 2), 0x6805: ("61FB", 3),
    0x6806: ("6212", 3), 0x6807: ("6229", 2), 0x6808: ("623E", 2),
    0x6809: ("6253", 2), 0x680C: ("6280", 2), 0x680D: ("61FB", 3),
    0x6814: ("62E8", 2), 0x681D: ("623E", 2), 0x681F: ("616D", 4),
    0x6820: ("6347", 4), 0x6821: ("6372", 2), 0x6822: ("61BD", 2),
    0x6823: ("6396", 2), 0x6824: ("63AB", 2), 0x6825: ("63C0", 3),
    0x6826: ("63D7", 3), 0x6827: ("63EE", 2), 0x6828: ("6403", 2),
    0x6829: ("6418", 2), 0x682C: ("6445", 2), 0x6834: ("64C5", 2),
    0x683D: ("6403", 2), 0x683F: ("616D", 4), 0x6843: ("65A7", 3),
}
STATEFUL = frozenset((0x6803, 0x6814, 0x6823, 0x6834))


@lru_cache(None)
def inventory():
    entries = {}
    def add(sample):
        if not sample:
            return
        require("parts" in sample, "Unsupported source codec")
        name = sample["sample"]
        if name in entries:
            require(entries[name]["parts"] == sample["parts"], "Conflicting sample payload")
        entries[name] = sample
    for font in (0, 1):
        for sample in sfx_scan.effects(font):
            add(sample)
        for inst in instruments.catalog(font, True):
            if inst:
                for _, _, sample in inst["zones"]:
                    add(sample)
    for i in range(4):
        for _, _, _, sample in sfx_scan.drum(i):
            add(sample)
    return entries


def reviewed_sources():
    sequence_zero.image()  # pinned program; never silently reuse old rules
    obj = Object(assets.local("sequences/seq_0.prg.o").read_bytes(), ".data")
    symbols = {name: offset for name, offset, _, section in obj.symbols if section == obj.ro}
    def array(label, n):
        pos = symbols["ARRAY_" + label]
        result = obj.payload[pos:pos+n]
        require(len(result) == n, "Invalid source selector array")
        return result
    effects = sfx_scan.effects(0)
    result = {}
    for ident, (label, n) in VOICE_ARRAYS.items():
        result[ident] = {effects[i]["sample"] for i in array(label, n)}
    # Ocarina instrument selection via IO7. All six instrument slots have
    # a single sample across their full pitch range.
    inst = instruments.catalog(0, True)
    source_set = set()
    for i in array("5F30", 8):
        zones = inst[i]["zones"]
        require(len(zones) == 1, "Review contextual ocarina zones")
        source_set.add(zones[0][2]["sample"])
    for ident in (0x5800, 0x5807):
        result[ident] = source_set.copy()
    return result


def fingerprint(runner):
    files = [runner[0], runner[1] / "aspMainText", runner[1] / "aspMainData",
             Path(__file__), Path(sfx_scan.__file__), Path(sequence_zero.__file__),
             *(assets.local(p) for p in ("sequences/seq_0.prg.o",
                "soundfonts/Soundfont_0.o", "soundfonts/Soundfont_1.o",
                "samplebanks/SampleBank_0.o")),
             *sorted((assets.REPO / "include/tables/sfx").glob("*bank_table.h"))]
    h = hashlib.sha256()
    for path in files:
        h.update(path.read_bytes())
    return h.hexdigest()


def prepare():
    runner = run_task.prepare_runner("seq0")
    digest = fingerprint(runner)
    names = sfx_scan.catalog()
    if INDEX.is_file():
        try:
            data = json.loads(INDEX.read_text())
            if data["fingerprint"] == digest and set(data["sounds"]) == {str(i) for i in names}:
                return data["sounds"]
        except (ValueError, KeyError, TypeError):
            pass
    supplemental = reviewed_sources()
    known = set(inventory()) | {f"wave-{i}" for i in range(8)}
    print("Indexing Sequence 0 sources (one local dry scan)...", flush=True)
    records, scan_results = {}, []
    with ThreadPoolExecutor(max_workers=5) as pool:
        for i, row in zip(names, pool.map(lambda ident: sfx_scan.scan(runner, ident), names)):
            status, reason, sources, *_ = row
            scan_results.append(row)
            choices = set(sources) | supplemental.get(i, set())
            require(choices <= known, "Unknown indexed source")
            records[str(i)] = dict(sources=sorted(choices), observed=sorted(sources),
                                   status=status, reason=reason,
                                   evidence="reviewed variants" if i in supplemental else "dry scan",
                                   partial=status == "blocked")
            if len(records) % 100 == 0:
                print(f"Sources: {len(records)}/{len(names)}", flush=True)
    sfx_scan.report(names, scan_results)
    INDEX.parent.mkdir(parents=True, exist_ok=True)
    target = INDEX.with_suffix(".tmp")
    target.write_text(json.dumps(dict(fingerprint=digest, sounds=records), indent=2))
    target.replace(INDEX)
    print(f"Indexed {len(records)} SFX IDs, {sum(len(r['sources']) for r in records.values())} source links", flush=True)
    return records


@lru_cache(None)
def paths():
    xml = assets.local("samplebanks/SampleBank_0.xml")
    if not xml.is_file():
        xml = assets.REPO / "assets/audio/samplebanks/SampleBank_0.xml"
    mapping = {}
    for node in ET.parse(xml).findall(".//Sample"):
        name = "SampleBank_0_" + node.attrib["Name"] + "_Off"
        path = assets.REPO / node.attrib["Path"]
        if not path.is_file():
            path = assets.local("samples/SampleBank_0/" + path.name)
        mapping[name] = path
    return mapping


def metadata(source):
    if re.fullmatch(r"wave-[0-7]", source):
        index = int(source[-1])
        return dict(label=wave_demo.NAMES[index].replace("-", " ").capitalize(),
                    kind="wave", available=(decode.BUILD / "test_waves").is_file())
    sample = inventory()[source]
    path = paths().get(source)
    return dict(label=path.name if path else source, kind="sample",
                available=bool(path and path.is_file()), loop=bool(sample["count"]))


def decode_source(source):
    """Mono s16le at the source's actual COMM rate, one traversal, no ADSR."""
    if re.fullmatch(r"wave-[0-7]", source):
        raw = subprocess.check_output([decode.BUILD / "test_waves"], text=True, timeout=5)
        tables = [tuple(map(int, row.split())) for row in raw.splitlines()]
        require(len(tables) == 8 and all(len(t) == 64 for t in tables), "Invalid waveform tables")
        return wave_demo.RATE, decode.little_endian(wave_demo.tone(tables[int(source[-1])]))
    require(source in inventory(), "Unknown source")
    path = paths().get(source)
    require(path and path.is_file(), "Local AIFC not available; build/extract the audio assets")
    sample = inventory()[source]
    original = assets.reference(path.read_bytes(), allow_small=True)
    data, book, _ = sample["parts"]
    small = sample["small"]
    data = decode.unpad(data, small)
    require(original["codec"] == (b"ADP5" if small else b"ADP9") and
            data == decode.unpad(original["sample"], small) and book == original["book"],
            "AIFC and built sample differ; rebuild audio assets")
    pcm = decode.reference(data, book, small=small)
    frames, rate = original["frames"], original["rate"]
    require(0 < frames <= len(pcm)//2 and 3000 <= rate <= 96000, "Invalid source metadata")
    return rate, decode.little_endian(pcm[:frames*2])


class RawStream:
    """The browser shares one stereo PCM transport; duplicate mono exactly."""
    def __init__(self, source):
        require(isinstance(source, str) and (source in inventory() or
                re.fullmatch(r"wave-[0-7]", source)), "Unknown source")
        self.sources = (source,)
        self.rate = 0
        self.frames = 512
        self.scheduled_stop = None
        self.silent = False
        self._cancel = threading.Event()

    def __enter__(self):
        self.rate, self.pcm = decode_source(self.sources[0])
        return self

    def __exit__(self, *args):
        self.cancel()

    def cancel(self):
        self._cancel.set()

    @property
    def cancelled(self):
        return self._cancel.is_set()

    def __iter__(self):
        for i in range(0, len(self.pcm), 2*self.frames):
            if self.cancelled:
                return
            block = self.pcm[i:i+2*self.frames]
            yield b"".join(block[j:j+2]*2 for j in range(0, len(block), 2))


if __name__ == "__main__":
    prepare()
