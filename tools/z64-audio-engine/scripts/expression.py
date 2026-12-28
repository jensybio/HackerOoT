"""Pack timeline controls and join the native tick trace to source metadata."""
import csv
from pathlib import Path
import struct
import xml.etree.ElementTree as ET

import assets
from elf_reader import require
import instruments


def integer(value, low=0, high=255):
    require(type(value) is int and low <= value <= high, f"Expected integer {low}..{high}")
    return value


def pack(item, event_id, start, length, schedule):
    spec = item.get("expression", {})
    require(isinstance(spec, dict) and set(spec) <= {
        "bendRange", "vibratoDelay", "glide", "controls"
    }, "Invalid expression")
    span = integer(spec.get("bendRange", 2), 2, 12)
    require(span in (2, 12), "Bend range must be 2 or 12 semitones")
    delay = integer(spec.get("vibratoDelay", 0))
    target = time = 0
    if "glide" in spec:
        glide = spec["glide"]
        require("instrument" in item and isinstance(glide, dict) and set(glide) == {"to", "time"},
                "A glide requires an instrument, to and time")
        target = instruments.semitone(glide["to"])
        time = integer(glide["time"], 1)
    controls = spec.get("controls", [])
    require(isinstance(controls, list), "Expected a controls array")
    values = []
    bend, depth, rate = 0, 0, 64
    for point in controls:
        require(isinstance(point, dict) and set(point) <= {"at", "bend", "depth", "rate", "ramp"},
                "Invalid control point")
        tick = schedule(point["at"], length)
        if not values and tick > start:
            values.append((start, bend, depth, rate, 0))
        require(tick >= start and (not values or tick > values[-1][0]), "Control ticks must increase")
        bend = integer(point.get("bend", bend), -128, 127)
        depth = integer(point.get("depth", depth))
        rate = integer(point.get("rate", rate))
        ramp = integer(point.get("ramp", 0))
        require(not ramp or tick > start, "Ramps require a previous tick")
        values.append((tick, bend, depth, rate, ramp))
    if not values:
        values.append((start, bend, depth, rate, 0))
    require(len(values) <= 16, "At most 16 control points including voice start")
    head = struct.pack("<6I", event_id, int(span == 12), delay, target, time, len(values))
    return head + b"".join(struct.pack("<IiIII", *v) for v in values).ljust(320, b"\0")


def rows(raw, events, samples):
    names = {}
    bank = assets.local("samplebanks/SampleBank_0.xml")
    if bank.is_file():
        for node in ET.parse(bank).iter("Sample"):
            names[node.get("Name")] = Path(node.get("Path", "")).name
    for record in struct.iter_unpack("<8I5f", raw):
        tick, frame, slot, event, pitch, pan, left, right, base, bend, vib, glide, velocity = record
        item = events[event]
        sample = samples[event][len("SampleBank_0_"):-4]
        yield dict(seconds=frame/32000, frame=frame, tick=tick, slot=slot, event=event,
                   instrument=item.get("instrument", ""), note=item.get("note", ""),
                   effect=item.get("effect", ""), sample=sample, aifc=names.get(sample, ""),
                   base_rate=base, bend=bend, vibrato=vib, glide=glide, pitch_q15=pitch,
                   velocity=velocity, pan=pan, target_left=left, target_right=right)


def save(path, records):
    require(records, "Empty trace")
    with path.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=records[0])
        writer.writeheader()
        writer.writerows(records)
    print(path)
