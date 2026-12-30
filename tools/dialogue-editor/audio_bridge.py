"""Loopback transport for the shared native SFX engine, not another mixer."""
import base64
import json
from pathlib import Path
import re
import subprocess
import sys
import threading
import time

ENGINE = Path(__file__).resolve().parents[1] / "z64-audio-engine"


def load_engine(build=True):
    """Prepare only the engine, never SFX Lab or its full source scan."""
    if build:
        subprocess.run(["make", "-C", str(ENGINE), "playback"], check=True, timeout=300)
    sys.path.insert(0, str(ENGINE / "scripts"))
    import playback
    import specs
    return AudioBridge(playback.Engine(), specs.NAMES)


class AudioBridge:
    def __init__(self, engine=None, spec_names=None):
        self.engine = engine
        self.names = dict(spec_names or {})
        self.lock = threading.Lock()
        self.active = None

    def metadata(self):
        return {
            "mixed": {name: ident for ident, name in self.engine.catalog.items()} if self.engine else {},
            "audioSpecs": [{"id": ident, "name": name} for ident, name in self.names.items()],
            "engineAvailable": self.engine is not None,
        }

    @staticmethod
    def request_id(body):
        token = body.get("request")
        if not isinstance(token, str) or not re.fullmatch(r"[a-zA-Z0-9_-]{1,80}", token):
            raise ValueError("Invalid preview request")
        return token

    def cancel(self, token=None):
        with self.lock:
            if self.active is None or (token is not None and self.active[0] != token):
                return False
            _, stream = self.active
            stream.cancel()
            self.active = None
            return True

    def open(self, body):
        token = self.request_id(body)
        if self.engine is None:
            raise RuntimeError("Lydmotoren er ikke tilgjengelig.")
        ident, spec, echo, seed = (body.get(k) for k in ("id", "spec", "echo", "seed"))
        if (type(ident) is not int or ident not in self.engine.catalog or
                type(spec) is not int or spec not in self.names or
                type(echo) is not int or not 0 <= echo <= 127 or
                type(seed) is not int or not 0 <= seed <= 0xffffffff):
            raise ValueError("Invalid SFX ID, spec, echo or seed")
        stream = self.engine.stream(ident, spec=spec, echo=echo, seed=seed, mix="full", live=True)
        with self.lock:
            if self.active:
                if self.active[0] == token:
                    raise ValueError("Duplicate preview request")
                self.active[1].cancel()
            self.active = (token, stream)
        return token, stream

    def serve(self, handler, token, stream):
        """One native live worker. Pace delivery and cancel on disconnect."""
        def emit(obj):
            handler.wfile.write((json.dumps(obj, separators=(",", ":")) + "\n").encode())
            handler.wfile.flush()

        try:
            with stream:
                handler.send_response(200)
                handler.send_header("Content-Type", "application/x-ndjson; charset=utf-8")
                handler.send_header("Cache-Control", "no-store")
                handler.send_header("X-Content-Type-Options", "nosniff")
                handler.end_headers()
                emit({"type": "format", "rate": stream.rate, "channels": 2})
                batch = bytearray()
                total = 0
                clock = None
                for block in stream:
                    batch.extend(block)
                    total += len(block)
                    if len(batch) < 4 * stream.frames * 4:
                        continue
                    if clock is None:
                        clock = time.monotonic()
                    delay = total / (4 * stream.rate) - (time.monotonic() - clock) - .18
                    if delay > 0 and stream._cancel.wait(delay):
                        break
                    if stream.cancelled:
                        break
                    emit({"type": "pcm", "data": base64.b64encode(batch).decode("ascii")})
                    batch.clear()
                if not stream.cancelled:
                    if batch:
                        emit({"type": "pcm", "data": base64.b64encode(batch).decode("ascii")})
                    emit({"type": "done", "frames": total // 4, "silent": stream.silent})
                else:
                    emit({"type": "cancelled"})
        except (BrokenPipeError, ConnectionResetError):
            stream.cancel()
        except (ValueError, KeyError, TypeError, OSError, subprocess.SubprocessError) as error:
            try:
                emit({"type": "error", "message": str(error)})
            except OSError:
                pass
        finally:
            with self.lock:
                if self.active and self.active[0] == token and self.active[1] is stream:
                    self.active = None
