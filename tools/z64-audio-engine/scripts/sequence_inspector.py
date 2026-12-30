"""Bounded read-only SFX diagnostics from the actual native interpreter."""
from collections import defaultdict
from functools import lru_cache
import math
import re
from pathlib import Path

import gameplay
import specs
import sfx_scan
from elf_reader import require

WINDOW = 4
HARD_LIMIT = 7
MAX_INSTRUCTIONS = 240
STATE_NAMES = ("Disabled", "Initial", "Start loop", "Loop", "Fade", "Hang", "Decay", "Release", "Sustain")
PARAMETERS = ("basePitch", "vibrato", "portamento", "velocity", "envelope", "pan",
              "channelPitch", "layerBend", "resamplingRate", "left", "right", "gain", "send")


@lru_cache(None)
def opcode_names():
    header = Path(__file__).resolve().parents[3] / "include/audio/aseq.h"
    result = {}
    for symbol, value in re.findall(r"^#define ASEQ_OP_(\w+)\s+(0x[0-9A-Fa-f]+)\b", header.read_text(), re.M):
        if symbol == "CONTROL_FLOW_FIRST":
            continue
        result[symbol] = int(value, 16)
    return result


def opcode(kind, cmd):
    names = opcode_names()
    scope = ("SEQ", "CHAN", "LAYER")[kind]
    if kind == 2 and cmd < 0xc0:
        return ("NOTEDVG", "NOTEDV", "NOTEVG")[cmd >> 6] + f" · key {cmd & 63}"
    if kind == 2 and 0xd0 <= cmd < 0xf0:
        return ("LDSHORTVEL" if cmd < 0xe0 else "LDSHORTGATE") + f" · {cmd & 15}"
    if kind == 1 and cmd < 0xa0:
        base = cmd & (0xf8 if cmd >= 0x70 else 0xf0)
    elif kind == 0 and cmd < 0xc0:
        base = cmd & 0xf0
    else:
        base = cmd
    # Version 0 uses RANDPTR at BD rather than the later SAMPLESTART alias.
    if kind == 1 and cmd == 0xbd:
        return "RANDPTR"
    for name, val in names.items():
        if val == base and name.startswith(scope + "_"):
            return name[len(scope)+1:] + (f" · {cmd-base}" if cmd != base else "")
    for name, val in names.items():
        if val == cmd and "_" not in name:
            return name
    return f"Opcode 0x{cmd:02X}"


def description(kind, cmd, args):
    """Explain unambiguous operands; the actual opcode bytes remain visible."""
    if not args:
        return ""
    name = opcode(kind, cmd).split(" · ", 1)[0]
    value = args[0]
    if name in ("BEND", "BENDFINE"):
        signed = value if value < 128 else value - 256
        return f"Pitch bend index {signed:+d}"
    if name == "FREQSCALE" and len(args) == 2:
        return f"Pitch multiplier {(args[0]*256+args[1])/32768:.4f}×"
    if name == "PORTAMENTO" and len(args) >= 3:
        time = args[2] if value & 0x80 or args[2] < 128 or len(args) < 4 else (args[2]&127)*256+args[3]
        return f"Glide mode {value & 127}, target key {args[1]}, time {time}" + (" (special)" if value & 128 else "")
    if name == "ENV" and len(args) >= 2:
        return f"Envelope at 0x{args[0]*256+args[1]:04X}" + (f", decay index {args[2]}" if kind == 2 and len(args) == 3 else "")
    labels = {"INSTR":"Instrument selector", "PAN":"Channel pan", "NOTEPAN":"Layer pan",
              "VOL":"Volume", "VOLEXP":"Volume scale", "RELEASERATE":"Decay index",
              "REVERB":"Reverb send", "VIBFREQ":"Vibrato rate index", "VIBDEPTH":"Vibrato depth index",
              "VIBDELAY":"Vibrato delay index", "RANDVEL":"Velocity random variance",
              "RANDGATE":"Gate random variance", "RAND":"Random modulus",
              "SHORTVEL":"Short-note velocity", "SHORTGATE":"Short-note gate",
              "FONT":"Font selector", "SUSTAIN":"Sustain", "TRANSPOSE":"Transpose operand"}
    return f"{labels[name]}: {value}" if name in labels and len(args) == 1 else ""


def summarize(trace, sources, spec):
    rate, frames = specs.timing(spec)
    ticks = (frames + 16) // 208 + 1
    # The actual audio task divides its buffer into aligned subupdates.
    # Present task-relative time, not gameplay frames.
    chunk = frames // ticks & ~7
    offsets, remaining = [], frames
    for i in range(ticks, 0, -1):
        offsets.append(frames - remaining)
        length = (remaining if i == 1 else chunk + 8 if remaining // i >= chunk + 8
                  else chunk - 8 if remaining // i <= chunk - 8 else chunk)
        remaining -= length

    def seconds(tick):
        # Original synthesis chooses samplesPerTick (aligned) except last update.
        task, sub = divmod(tick, ticks)
        return round((task * frames + offsets[sub]) / rate, 6)

    params, voices, splits = {}, {}, {}
    operations = []
    current = None
    for line in trace:
        tag, *fields = line.split(",")
        if tag == "op":
            tick, kind, pc, cmd, channel, layer = map(int, fields)
            current = [tick, kind, pc, cmd, channel, layer, []]
            operations.append(current)
        elif tag == "read" and current is not None:
            pc, byte = map(int, fields)
            # Do not present non-contiguous reads as inline operands.
            if pc == current[2] + len(current[6]):
                current[6].append(byte)
        elif tag == "param":
            tick, slot, generation, channel, layer = map(int, fields[:5])
            base, vib, glide, velocity, env = map(float, fields[5:10])
            pan, state = map(int, fields[10:12])
            chan_pitch, layer_bend = map(float, fields[12:14])
            params[tick, slot] = (generation, channel, layer, state,
                                  [base, vib, glide, velocity, env, pan, chan_pitch, layer_bend])
        elif tag == "source":
            tick, slot, _, split, _, _ = map(int, fields)
            splits[tick, slot] = split
        elif tag == "voice":
            tick, slot, left, pitch, right = map(int, fields)
            voices[tick, slot] = (left, pitch, right)
    layers = {}
    unmapped = 0
    for tick, slot, inst, zone, gain, source, bus, send in sources:
        sample = params.get((tick, slot))
        if sample is None:
            unmapped += 1
            continue
        generation, channel, layer, state, values = sample
        if channel < 0 or layer < 0:
            unmapped += 1
            continue
        key = (channel, layer)
        info = layers.setdefault(key, {"channel": channel, "layer": layer, "notes": {}, "sources": set(),
                                       "states": set(), "parameters": {}, "first": seconds(tick),
                                       "last": seconds(tick)})
        info["sources"].add(source)
        info["states"].add(STATE_NAMES[state] if state < len(STATE_NAMES) else str(state))
        info["last"] = seconds(tick)
        note = info["notes"].setdefault((slot, generation), {"slot": slot, "generation": generation,
                                            "sources": set(), "start": seconds(tick), "end": seconds(tick)})
        note["end"] = seconds(tick)
        note["sources"].add(source)
        left, pitch, right = voices[tick, slot]
        # Two-part resampling doubles the packed Q15 rate.
        numbers = values + [pitch / 32768 * (2 if splits[tick, slot] else 1), left, right, gain, send]
        for name, value in zip(PARAMETERS, numbers):
            if value == "" or value == -1 or not math.isfinite(value):
                continue
            bounds = info["parameters"].setdefault(name, [value, value])
            bounds[0] = min(bounds[0], value)
            bounds[1] = max(bounds[1], value)
    channels = {c for c, _ in layers}
    channels.update(c for _, k, _, _, c, l, _ in operations if k == 2 and c >= 0)
    groups = defaultdict(dict)
    for tick, kind, pc, cmd, channel, layer, raw in operations:
        if kind != 0 and channel not in channels:
            continue
        if kind == 2 and (channel, layer) not in layers:
            layers[channel, layer] = {"channel": channel, "layer": layer, "notes": {}, "sources": set(),
                                      "states": set(), "parameters": {}, "first": seconds(tick), "last": seconds(tick)}
        group = groups[channel, layer if kind == 2 else -1]
        args = tuple(raw[1:]) if raw and raw[0] == cmd else ()
        key = (pc, cmd, args)
        if key not in group:
            group[key] = {"pc": pc, "opcode": cmd, "name": opcode(kind, cmd), "args": list(args), "description": description(kind, cmd, args),
                          "first": seconds(tick), "last": seconds(tick), "count": 0}
        row = group[key]
        row["last"] = seconds(tick)
        row["count"] += 1

    def instructions(key):
        rows = list(groups[key].values())
        return {"rows": rows[:MAX_INSTRUCTIONS], "total": len(rows),
                "executions": sum(r["count"] for r in rows)}

    result = []
    for channel in sorted(channels):
        children = []
        for key, info in sorted(layers.items()):
            if key[0] != channel:
                continue
            info["sources"] = sorted(info["sources"])
            info["states"] = sorted(info["states"])
            notes = list(info["notes"].values())
            info["noteCount"] = len(notes)
            info["notes"] = notes[:MAX_INSTRUCTIONS]
            for note in info["notes"]:
                note["sources"] = sorted(note["sources"])
            info["instructions"] = instructions(key)
            children.append(info)
        result.append({"channel": channel, "instructions": instructions((channel, -1)), "layers": children})
    return {"channels": result, "unmappedUpdates": unmapped,
            "sequenceInstructions": instructions((-1, -1))}


def analyze(runner, catalog, ident, *, seed, spec, mix, echo, stop=None, preset=None):
    require(type(ident) is int and ident in catalog, "Unknown SFX ID")
    require(type(seed) is int and 0 <= seed <= 0xffffffff, "Invalid seed")
    require(type(spec) is int and spec in specs.SUPPORTED, "Unknown spec")
    require(type(echo) is int and 0 <= echo <= 127, "Echo outside 0..127")
    require(mix in ("dry", "full", "wet"), "Expected dry, full or wet")
    require(stop is None or (type(stop) in (float, int) and 0.1 <= stop <= 60), "Invalid stop")
    profile, duration = gameplay.resolve(ident, preset)
    rate, frames = specs.timing(spec)
    requested = gameplay.task_stop(stop, duration, rate, frames)
    cap = round(WINDOW * rate / frames)
    task = min(requested, cap) if requested else cap
    room = (spec << 10) | (0 if mix == "dry" else (256 if mix == "full" else 512) + echo)
    trace = []
    pcm, rows, finished, stopped = sfx_scan.probe(runner, ident, seed, task, room, trace, profile,
                                                  inspect=True, max_seconds=HARD_LIMIT)
    result = summarize(trace, rows, spec)
    result.update(id=ident, seed=seed, spec=spec, mix=mix, echo=echo, preset=preset,
                  duration=len(pcm) / 4 / rate, finished=finished, stopped=stopped,
                  stopTask=task if stopped else None, stopSeconds=task * frames / rate if stopped else None,
                  capped=stopped and (not requested or requested > cap),
                  observedSources=sorted({row[5] for row in rows}))
    return result
