"""Local SFX playback API. Each iteration yields one stereo signed LE16 task."""
import argparse
import hashlib
import os
import select
import time
from collections import OrderedDict
from contextlib import redirect_stdout
import subprocess
import sys
import tempfile
import threading

from elf_reader import require
import layered
import run_task
import sfx_scan
import specs
import gameplay


class Engine:
    """One local asset snapshot. Create once at tool startup."""

    def __init__(self):
        self.binary, self.folder = run_task.prepare_runner("stream")
        self.catalog = sfx_scan.catalog()
        self._plans = OrderedDict()
        self._live_plans = OrderedDict()
        self._lock = threading.Lock()

    def stream(self, ident, *, seed=0x12345678, stop=None, mix="full", echo=0, spec=0, live=False, preset=None):
        require(ident in self.catalog, "Unknown SFX ID")
        require(isinstance(seed, int) and 0 <= seed <= 0xffffffff, "Invalid seed")
        require(isinstance(spec, int) and spec in specs.SUPPORTED, "Unknown spec")
        require(isinstance(echo, int) and 0 <= echo <= 127, "Echo outside 0..127")
        require(mix in ("dry", "full", "wet"), "Expected dry, full or wet")
        require(isinstance(live, bool), "Invalid live mode")
        limit = 60 if live else 9
        require(stop is None or (isinstance(stop, (int, float)) and 0.1 <= stop <= limit),
                f"Stop outside 0.1..{limit} seconds")
        profile, duration = gameplay.resolve(ident, preset)
        room = (spec << 10) | (0 if mix == "dry" else (256 if mix == "full" else 512) + echo)
        return (LiveStream if live else Stream)(self, ident, seed, stop, room, profile, duration)


class Stream:
    """Single consumer. Use as a context manager and cancel on transport stop."""

    def __init__(self, engine, ident, seed, stop, room, profile=0, duration=None):
        self.engine = engine
        self.rate, self.frames = specs.timing(room >> 10)
        self.key = ident, seed, room, stop, profile, duration
        self.launches = 0
        self.sources = ()
        self.silent = False
        self.scheduled_stop = None
        self._cancel = threading.Event()
        self._proc = None
        self._iterator = self._blocks()

    def __enter__(self):
        return self

    def __exit__(self, *args):
        self.cancel()
        self._iterator.close()

    def __iter__(self):
        return self._iterator

    @property
    def cancelled(self):
        return self._cancel.is_set()

    def cancel(self):
        self._cancel.set()
        proc = self._proc
        if proc is not None and proc.poll() is None:
            try:
                proc.kill()
            except ProcessLookupError:
                pass
            proc.wait()

    def _blocks(self):
        ident, seed, room, stop, profile, duration = self.key
        engine = self.engine
        tasks = 12 * self.rate // self.frames
        size = self.frames * 4
        auto = round(4 * self.rate / self.frames)
        task = gameplay.task_stop(stop, duration, self.rate, self.frames)
        with engine._lock:
            prepared = self.key in engine._plans
            known, task = engine._plans.get(self.key, ((), task))
        entries = list(known)
        sent = []
        while not self._cancel.is_set():
            packet = layered.pack(ident, entries, tasks, seed, 0x80000000 | task, room, profile)
            cmd = [engine.binary, engine.folder / "aspMainText", engine.folder / "aspMainData",
                   "--stream", "s16le"]
            # Anonymous input and diagnostic files keep large sample packets and
            # verbose traces from blocking each other. Only PCM uses the pipe.
            with tempfile.TemporaryFile() as source, tempfile.TemporaryFile() as log:
                source.write(packet)
                source.seek(0)
                with subprocess.Popen(cmd, stdin=source, stdout=subprocess.PIPE, stderr=log) as proc:
                    self._proc = proc
                    self.launches += 1
                    timer = threading.Timer(60, proc.kill)
                    timer.daemon = True
                    timer.start()
                    count = 0
                    held = []
                    try:
                        while not self._cancel.is_set():
                            block = proc.stdout.read(size)
                            if not block or self._cancel.is_set():
                                break
                            require(len(block) == size, "Partial PCM task")
                            count += 1
                            # Asset discovery may restart synthesis. Never emit a prefix twice.
                            if count <= len(sent):
                                require(block == sent[count-1], "Asset replay diverged")
                            elif not prepared and not task and count >= auto:
                                # Keep the optional four-second stop reversible.
                                held.append(block)
                            else:
                                sent.append(block)
                                yield block
                        if self._cancel.is_set():
                            return
                        status = proc.wait()
                    finally:
                        timer.cancel()
                        if proc.poll() is None:
                            proc.kill()
                        proc.wait()
                        self._proc = None
                log.seek(0)
                lines = log.read().decode(errors="replace").splitlines()
            if status == 42:
                need = next((x for x in reversed(lines) if x.startswith("need,")), None)
                require(need is not None, "Missing sample request")
                extra = sfx_scan.lookup(ident, *map(int, need.split(",")[1:]))
                require(extra and not any(e[0] == extra[0][0] for e in entries), "Repeated request")
                entries.extend(extra)
                continue
            reason = next((x for x in lines if x.startswith("unsupported,")), None)
            require(status == 0, reason or f"Playback worker exited {status}")
            require(count >= len(sent) and count, "Incomplete replay")
            if f"finished,{count*self.frames}" not in lines:
                require(not prepared and not task and count == tasks, "Release exceeded preview limit")
                task = auto
                continue
            signal = any(map(any, sent)) or any(map(any, held))
            has_sources = any(x.startswith("source,") for x in lines)
            self.silent = bool(not signal and sfx_scan.silent_reason(ident, lines))
            require(has_sources or self.silent, "No SFX sources")
            require((room >> 8) & 3 == 2 or signal or self.silent, "Silent SFX")
            labels = {(i, part): sample["sample"] for i, _, part, sample in entries}
            labels.update({(128 + wave, 1): f"wave-{wave}" for wave in range(8)})
            sources = set()
            for line in lines:
                if line.startswith("source,"):
                    _, _, _, instrument, _, part, _ = line.split(",")
                    sources.add(labels[int(instrument), int(part)])
            self.sources = tuple(sorted(sources))
            self.scheduled_stop = (task * self.frames - 184) / self.rate if task else None
            with engine._lock:
                engine._plans[self.key] = tuple(entries), task
                engine._plans.move_to_end(self.key)
                if len(engine._plans) > 64:
                    engine._plans.popitem(last=False)
            for block in held:
                if self._cancel.is_set():
                    return
                yield block
            return



class LiveStream(Stream):
    """Demand-driven task stream; release at a native task boundary, or cancel.

    The consumer owns pacing. A late asset request restarts deterministically
    and verifies the already-delivered prefix with a constant-size hash.
    """
    def __init__(self, engine, ident, seed, stop, room, profile=0, duration=None):
        self._release = threading.Event()
        self.delivered_tasks = 0
        self.diagnostic_bytes = 0
        super().__init__(engine, ident, seed, stop, room, profile, duration)

    def release(self):
        self._release.set()

    @staticmethod
    def _write(fd, data):
        view = memoryview(data)
        deadline = time.monotonic() + 30
        while view:
            if not select.select([], [fd], [], max(0, deadline - time.monotonic()))[1]:
                raise TimeoutError("Live worker input timeout")
            try:
                view = view[os.write(fd, view):]
            except BlockingIOError:
                continue

    @staticmethod
    def _read(fd, size):
        out = bytearray()
        deadline = time.monotonic() + 30
        while len(out) < size:
            if not select.select([fd], [], [], max(0, deadline - time.monotonic()))[0]:
                raise TimeoutError("Live worker output timeout")
            try:
                part = os.read(fd, size - len(out))
            except BlockingIOError:
                continue
            if not part:
                require(not out, "Partial live task")
                return None
            out.extend(part)
        return bytes(out)

    def _blocks(self):
        ident, seed, room, stop, profile, duration = self.key
        engine = self.engine
        asset_key = ident, seed, room, profile
        size = self.frames * 4
        task = gameplay.task_stop(stop, duration, self.rate, self.frames)
        if task: task = max(5, task)
        with engine._lock:
            entries = list(engine._live_plans.get(asset_key, ()))
        sent_hash = hashlib.sha256()
        signal = False
        while not self.cancelled:
            packet = layered.pack(ident, entries, 1, seed, 0x80000000 | task, room, profile)
            cmd = [engine.binary, engine.folder / "aspMainText", engine.folder / "aspMainData",
                   "--live", "s16le"]
            with tempfile.TemporaryFile() as log:
                with subprocess.Popen(cmd, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                                      stderr=log, bufsize=0) as proc:
                    self._proc = proc
                    self.launches += 1
                    count = 0
                    replay_hash = hashlib.sha256()
                    finished = False
                    try:
                        inp, out = proc.stdin.fileno(), proc.stdout.fileno()
                        os.set_blocking(inp, False)
                        os.set_blocking(out, False)
                        self._write(inp, packet)
                        while not self.cancelled:
                            command = b"N"
                            if (self._release.is_set() and count >= self.delivered_tasks
                                    and count >= 4 and (not task or task > count + 1)):
                                task = count + 1
                                command = b"S"
                            try:
                                self._write(inp, command)
                            except BrokenPipeError:
                                break
                            reply = self._read(out, size + 1)
                            if reply is None:
                                break
                            require(reply[0] in (0, 1), "Invalid live task header")
                            finished = bool(reply[0])
                            block = reply[1:]
                            count += 1
                            if count <= self.delivered_tasks:
                                replay_hash.update(block)
                                if count == self.delivered_tasks:
                                    require(replay_hash.digest() == sent_hash.digest(),
                                            "Live asset replay diverged")
                            else:
                                sent_hash.update(block)
                                self.delivered_tasks += 1
                                signal |= any(block)
                                yield block
                            if finished:
                                break
                        if self.cancelled:
                            return
                        status = proc.wait(timeout=10)
                    except (BrokenPipeError, OSError):
                        if self.cancelled:
                            return
                        raise
                    finally:
                        if proc.poll() is None:
                            proc.kill()
                        proc.wait()
                        self._proc = None
                log.seek(0)
                data = log.read(65537)
            self.diagnostic_bytes = len(data)
            require(len(data) <= 65536, "Live diagnostic limit exceeded")
            lines = data.decode(errors="replace").splitlines()
            if status == 42:
                need = next((x for x in reversed(lines) if x.startswith("need,")), None)
                require(need is not None, "Missing sample request")
                extra = sfx_scan.lookup(ident, *map(int, need.split(",")[1:]))
                require(extra and not any(e[0] == extra[0][0] for e in entries), "Repeated request")
                entries.extend(extra)
                continue
            reason = next((x for x in lines if x.startswith("unsupported,")), None)
            require(status == 0, reason or f"Live worker exited {status}")
            require(finished and count == self.delivered_tasks and
                    f"finished,{count * self.frames}" in lines, "Incomplete live stream")
            stopped = task and f"stop,{task}" in lines
            self.silent = bool(not signal and sfx_scan.silent_reason(ident, lines))
            labels = {(i, part): sample["sample"] for i, _, part, sample in entries}
            labels.update({(128 + wave, 1): f"wave-{wave}" for wave in range(8)})
            sources = set()
            for line in lines:
                if line.startswith("source,"):
                    _, _, _, instrument, _, part, _ = line.split(",")
                    sources.add(labels[int(instrument), int(part)])
            require(sources or self.silent or stopped, "No live SFX sources")
            require((room >> 8) & 3 == 2 or signal or self.silent or stopped, "Silent live SFX")
            self.sources = tuple(sorted(sources))
            self.scheduled_stop = (task * self.frames - 184) / self.rate if stopped else None
            with engine._lock:
                engine._live_plans[asset_key] = tuple(entries)
                engine._live_plans.move_to_end(asset_key)
                if len(engine._live_plans) > 64:
                    engine._live_plans.popitem(last=False)
            return

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--id", type=lambda s: int(s, 0), required=True)
    parser.add_argument("--spec", type=specs.resolve, default=0)
    parser.add_argument("--mix", choices=("dry", "full", "wet"), default="full")
    parser.add_argument("--echo", type=int, default=0)
    parser.add_argument("--stop", type=float)
    parser.add_argument("--live", action="store_true", help="Continue until natural end or interrupt")
    parser.add_argument("--preset", choices=gameplay.PRESETS)
    parser.add_argument("--seed", type=lambda s: int(s, 0), default=0x12345678)
    args = parser.parse_args()
    if sys.stdout.isatty():
        parser.error("Pipe stdout to an s16le stereo player")
    # Reserve the original pipe before build helpers spawn child processes.
    import os
    output = os.fdopen(os.dup(sys.stdout.fileno()), "wb", buffering=0)
    os.dup2(sys.stderr.fileno(), sys.stdout.fileno())
    with output, redirect_stdout(sys.stderr):
        with Engine().stream(args.id, spec=args.spec, mix=args.mix, echo=args.echo,
                             stop=args.stop, seed=args.seed, live=args.live, preset=args.preset) as stream:
            print(f"PCM s16le stereo {stream.rate} Hz")
            for block in stream:
                view = memoryview(block)
                while view:
                    view = view[output.write(view):]


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:
        pass
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        sys.exit(f"Playback failed: {error}")
