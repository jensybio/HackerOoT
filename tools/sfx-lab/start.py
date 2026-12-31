"""Loopback SFX Lab. Stream original engine PCM to a browser."""
import argparse
import base64
import errno
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import subprocess
import sys
import threading
import time

ROOT = Path(__file__).resolve().parent
ENGINE = ROOT.parent / "z64-audio-engine"
sys.path.insert(0, str(ENGINE / "scripts"))
import playback
import gameplay
import specs
import source_index
import sequence_inspector
import run_task

BANKS = ("Player", "Item", "Environment", "Enemy", "System", "Ocarina", "Voice")
STATIC = {"/": ("index.html", "text/html"), "/style.css": ("style.css", "text/css"),
          "/app.js": ("app.js", "text/javascript"), "/workspace.js": ("workspace.js", "text/javascript")}


def library(engine):
    index = source_index.prepare()
    sounds = []
    sources = set(source_index.inventory()) | {f"wave-{i}" for i in range(8)}
    for ident, name in engine.catalog.items():
        row = index[str(ident)]
        sounds.append({"id": ident, "name": name, "bank": BANKS[ident >> 12],
                       "font": int(ident >> 12 == 3), "status": row["status"],
                       "presets": gameplay.options(ident), "reason": row["reason"],
                       "sources": row["sources"], "sourceEvidence": row["evidence"],
                       "sourcePartial": row["partial"]})
    return {"sounds": sounds, "specs": [{"id": i, "name": name, "rate": specs.timing(i)[0]}
            for i, name in specs.NAMES.items()], "hasScan": True,
            "sourceMeta": {s: source_index.metadata(s) for s in sorted(sources)}}


class Server(ThreadingHTTPServer):
    daemon_threads = True

    def __init__(self, address, engine):
        super().__init__(address, Handler)
        self.engine = engine
        self.catalog = library(engine)
        self.lock = threading.Lock()
        self.active = {}
        self.slots = threading.BoundedSemaphore(2)
        self.inspector_slot = threading.Lock()
        self.inspector_runner = run_task.prepare_runner("seq0")

    def server_close(self):
        with self.lock:
            for stream in self.active.values():
                stream.cancel()
        super().server_close()


class Handler(BaseHTTPRequestHandler):
    def trusted(self):
        host = f"127.0.0.1:{self.server.server_port}"
        return self.headers.get("Host") == host and self.headers.get("Origin", f"http://{host}") == f"http://{host}"

    def headers_for(self, kind, status=200, length=None):
        self.send_response(status)
        self.send_header("Content-Type", kind)
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Content-Security-Policy", "default-src 'self'; connect-src 'self'; object-src 'none'; frame-ancestors 'none'")
        if length is not None:
            self.send_header("Content-Length", str(length))
        self.end_headers()

    def respond(self, obj, status=200):
        data = json.dumps(obj).encode()
        self.headers_for("application/json", status, len(data))
        self.wfile.write(data)

    def do_GET(self):
        if not self.trusted():
            return self.respond({"error": "Loopback only"}, 403)
        if self.path == "/api/catalog":
            return self.respond(self.server.catalog)
        if self.path in STATIC:
            name, mime = STATIC[self.path]
            data = (ROOT / name).read_bytes()
            self.headers_for(mime + "; charset=utf-8", length=len(data))
            self.wfile.write(data)
        else:
            self.respond({"error": "Not found"}, 404)

    def do_POST(self):
        if not self.trusted():
            return self.respond({"error": "Loopback only"}, 403)
        try:
            length = int(self.headers.get("Content-Length", "0"))
            if not 0 < length <= 2048 or self.headers.get_content_type() != "application/json":
                raise ValueError("Expected a small JSON request")
            body = json.loads(self.rfile.read(length))
            if not isinstance(body, dict):
                raise ValueError("Expected request object")
            rid = body["request"]
            if not isinstance(rid, str) or not 1 <= len(rid) <= 80:
                raise ValueError("Invalid request ID")
            if self.path == "/api/analyze":
                if not self.server.inspector_slot.acquire(blocking=False):
                    return self.respond({"error": "Sequence analysis busy; try again"}, 429)
                try:
                    result = sequence_inspector.analyze(
                        self.server.inspector_runner, self.server.engine.catalog, body["id"],
                        seed=body["seed"], spec=body["spec"], mix=body["mix"], echo=body["echo"],
                        stop=body.get("stop"), preset=body.get("preset"))
                    return self.respond(result)
                except (OSError, subprocess.SubprocessError) as error:
                    try:
                        return self.respond({"error": str(error)}, 500)
                    except OSError:
                        return
                finally:
                    self.server.inspector_slot.release()
            if self.path == "/api/cancel":
                with self.server.lock:
                    stream = self.server.active.get(rid)
                    if stream is not None:
                        stream.cancel()
                return self.respond({"cancelled": stream is not None})
            if self.path == "/api/release":
                with self.server.lock:
                    stream = self.server.active.get(rid)
                    released = isinstance(stream, playback.LiveStream)
                    if released:
                        stream.release()
                return self.respond({"released": released})
            if self.path == "/api/source":
                source = body["source"]
                if not isinstance(source, str) or source not in self.server.catalog["sourceMeta"]:
                    raise ValueError("Unknown indexed source")
                stream = source_index.RawStream(source)
            elif self.path == "/api/play":
                stream = self.server.engine.stream(body["id"], spec=body["spec"], mix=body["mix"],
                                                   echo=body["echo"], seed=body.get("seed", 0x12345678),
                                                   stop=body.get("stop"), live=body.get("live", False), preset=body.get("preset"))
            else:
                return self.respond({"error": "Not found"}, 404)
        except (ValueError, KeyError, TypeError) as error:
            return self.respond({"error": str(error)}, 400)
        if not self.server.slots.acquire(blocking=False):
            return self.respond({"error": "Playback busy, try again"}, 429)
        try:
            with self.server.lock:
                if rid in self.server.active:
                    return self.respond({"error": "Duplicate request"}, 409)
                self.server.active[rid] = stream
            try:
                self.headers_for("application/x-ndjson; charset=utf-8")
                with stream:
                    self.send_line({"type": "format", "rate": stream.rate, "channels": 2})
                    batch = bytearray()
                    total = 0
                    clock = None
                    for block in stream:
                        batch.extend(block)
                        total += len(block)
                        if len(batch) >= 4 * stream.frames * 4:
                            if isinstance(stream, playback.LiveStream):
                                # Generate no more than ~180 ms ahead of real time.
                                # The pipe itself is pull-driven, and the browser
                                # caps its scheduled Web Audio buffers separately.
                                if clock is None:
                                    clock = time.monotonic()
                                delay = total / (4 * stream.rate) - (time.monotonic() - clock) - .18
                                if delay > 0 and stream._cancel.wait(delay):
                                    break
                            self.send_pcm(batch)
                            batch.clear()
                    if batch and not stream.cancelled:
                        self.send_pcm(batch)
                    if not stream.cancelled:
                        self.send_line({"type": "done", "frames": total // 4, "sources": stream.sources,
                                        "stop": stream.scheduled_stop, "silent": stream.silent})
                    else:
                        self.send_line({"type": "cancelled"})
            except (BrokenPipeError, ConnectionResetError):
                stream.cancel()
            except (ValueError, KeyError, TypeError, OSError, subprocess.SubprocessError) as error:
                try:
                    self.send_line({"type": "error", "message": str(error)})
                except OSError:
                    pass
            finally:
                with self.server.lock:
                    self.server.active.pop(rid, None)
        finally:
            self.server.slots.release()

    def send_line(self, obj):
        self.wfile.write((json.dumps(obj, separators=(",", ":")) + "\n").encode())
        self.wfile.flush()

    def send_pcm(self, data):
        self.send_line({"type": "pcm", "data": base64.b64encode(data).decode("ascii")})


DEFAULT_PORT = 38472


def lab_server(engine, port=None):
    """Stable local origin for workspace preferences, with a collision fallback."""
    try:
        return Server(("127.0.0.1", DEFAULT_PORT if port is None else port), engine)
    except OSError as error:
        if port is not None or error.errno != errno.EADDRINUSE:
            raise
        print(f"SFX Lab port {DEFAULT_PORT} is occupied; using a temporary port.", flush=True)
        return Server(("127.0.0.1", 0), engine)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, help="override the default loopback port; 0 chooses a free port")
    parser.add_argument("--no-browser", action="store_true")
    parser.add_argument("--no-build", action="store_true", help="use prepared engine objects")
    args = parser.parse_args()
    if not args.no_build:
        subprocess.run(["make", "-C", str(ENGINE), "inspector"], check=True)
    engine = playback.Engine()
    with lab_server(engine, args.port) as server:
        url = f"http://127.0.0.1:{server.server_port}/"
        print(f"SFX Lab 0.6 | {url}", flush=True)
        if not args.no_browser:
            sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
            from tool_window import open_tool_window
            open_tool_window(url)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == "__main__":
    main()
