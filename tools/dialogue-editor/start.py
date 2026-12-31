"""Serve the editor and save custom messages on loopback."""
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from sfx_preview import preview_files
from message_store import Conflict, write_messages
from audio_bridge import AudioBridge, load_engine
import argparse
import errno
import subprocess
import sys
import json
import re
from collections import Counter, defaultdict

HERE = Path(__file__).resolve().parent
HEADER = HERE.parent.parent / "assets/text/message_data.h"
INDEX = "/tools/dialogue-editor/index.html"
SEGMENTS = HERE.parent.parent / "extracted/ntsc-1.0/baserom"
FILES = {
    "/font.i4": (SEGMENTS / "nes_font_static", "application/octet-stream"),
    "/boxes.i4": (SEGMENTS / "message_static", "application/octet-stream"),
    INDEX: (HERE / "index.html", "text/html"),
    "/audio-preview.js": (HERE / "audio-preview.js", "text/javascript"),
    "/assets/text/message_data.h": (HEADER, "text/plain"),
}


def catalog(previews, audio=None):
    """Summarize local English vanilla text without shipping the script."""
    root = HERE.parent.parent
    sounds = set()
    sound_ids = {}
    for path in (root / "include/tables/sfx").glob("*bank_table.h"):
        raw = path.read_text()
        for ident, name in re.findall(r"/\*\s*(0x[\da-fA-F]+)\s*\*/\s*DEFINE_SFX\(\s*[^,]+,\s*(NA_SE_\w+)", raw):
            sound_ids[name] = int(ident, 16)
        table = re.sub(r"/\*.*?\*/|//[^\n]*", "", raw, flags=re.S)
        sounds.update(re.findall(r"DEFINE_SFX\s*\([^,]+,\s*(NA_SE_\w+)", table))
    vanilla = SEGMENTS.parent / "text/message_data.h"
    counts = defaultdict(Counter)
    examples = defaultdict(Counter)
    if vanilla.is_file():
        for definition in re.split(r"(?m)^DEFINE_MESSAGE\w*\(", vanilla.read_text())[1:]:
            slots = re.split(r"(?m)^\s*MSG\(", definition)
            if len(slots) < 3:
                continue
            color = "DEFAULT"
            for name, reset, literal in re.findall(
                    r'COLOR\((\w+)\)|(BOX_BREAK)|"((?:[^"\\]|\\.)*)"', slots[2]):
                if name or reset:
                    color = name or "DEFAULT"
                    continue
                for symbol in re.findall(r"\[[A-Za-z-]+\]|▼", literal):
                    counts[symbol][color] += 1
                phrase = literal.replace("\\n", " ").strip()
                if 1 <= len(phrase) <= 32:
                    examples[color][phrase] += 1
    return json.dumps({
        "sounds": sorted(sounds),
        "soundIds": sound_ids,
        **(audio or AudioBridge()).metadata(),
        "previews": sorted(previews),
        "colors": {key: c.most_common(1)[0][0] for key, c in counts.items()},
        "examples": {key: [t for t, _ in c.most_common(5)] for key, c in examples.items()}
    }).encode()


class Handler(BaseHTTPRequestHandler):
    def do_POST(self):
        host = f"127.0.0.1:{self.server.server_port}"
        if (self.path not in ("/save", "/audio/play", "/audio/cancel") or self.headers.get("Host") != host or
                self.headers.get("Origin") != "http://" + host or
                self.headers.get_content_type() != "application/json"):
            return self.send_error(403)
        if self.path.startswith("/audio/"):
            return self.audio_post()
        try:
            size = int(self.headers.get("Content-Length", "0"))
            if not 0 < size <= 4 * 1024 * 1024:
                return self.send_error(413)
            data = json.loads(self.rfile.read(size))
            result = write_messages(HEADER, SEGMENTS.parent / "text/message_data.h", data)
        except Conflict:
            return self.respond("Filen er endret utenfor editoren. Kopier utkast før omlasting.".encode(),
                                "text/plain", 409)
        except OSError:
            return self.respond("Sjekk filtilgang og ekstrahert vanilla-fil.".encode(), "text/plain", 500)
        except (ValueError, StopIteration, KeyError, TypeError):
            return self.respond("Kontroller ID, tekst, kontrollkoder og tomme sider.".encode(), "text/plain", 400)
        self.respond(result.encode(), "text/plain")

    def audio_post(self):
        try:
            size = int(self.headers.get("Content-Length", "0"))
            if not 0 < size <= 2048:
                return self.send_error(413)
            data = json.loads(self.rfile.read(size))
            if not isinstance(data, dict):
                raise ValueError("Expected object")
            if self.path == "/audio/cancel":
                cancelled = self.server.audio.cancel(self.server.audio.request_id(data))
                return self.respond(json.dumps({"cancelled": cancelled}).encode(), "application/json")
            token, stream = self.server.audio.open(data)
        except (ValueError, TypeError, KeyError):
            return self.respond(json.dumps({"error": "Ugyldig SFX-forespørsel."}).encode(), "application/json", 400)
        except RuntimeError as error:
            return self.respond(json.dumps({"error": str(error)}).encode(), "application/json", 503)
        self.server.audio.serve(self, token, stream)

    def do_GET(self):
        if self.headers.get("Host") != f"127.0.0.1:{self.server.server_port}":
            return self.send_error(403)
        if self.path == "/vanilla-ids.json":
            try:
                source = (SEGMENTS.parent / "text/message_data.h").read_text(encoding="utf-8")
            except (OSError, UnicodeError):
                return self.send_error(404)
            ids = sorted({int(value, 16) for value in re.findall(
                r"\bDEFINE_MESSAGE\w*\s*\(\s*(0[xX][\da-fA-F]+)", source)})
            if not ids:
                return self.send_error(422)
            return self.respond(json.dumps(ids).encode(), "application/json")
        if self.path == "/catalog.json":
            return self.respond(catalog(self.server.previews, getattr(self.server, "audio", None)), "application/json")
        if self.path.startswith("/preview/"):
            path = self.server.previews.get(self.path[len("/preview/"):])
            if not path:
                return self.send_error(404)
            try:
                wav = path.read_bytes()
            except OSError:
                return self.send_error(404)
            return self.respond(wav, "audio/wav")
        if self.path not in FILES:
            return self.send_error(404)
        path, mime = FILES[self.path]
        try:
            body = path.read_bytes()
        except OSError:
            return self.send_error(404)
        self.respond(body, mime)

    def respond(self, body, mime, status=200):
        self.send_response(status)
        self.send_header("Content-Type", mime + ("; charset=utf-8" if mime.startswith("text") else ""))
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)


DEFAULT_PORT = 38471


def editor_server(port=None):
    """Use a stable origin for workspace preferences, without blocking a second editor."""
    try:
        return ThreadingHTTPServer(("127.0.0.1", DEFAULT_PORT if port is None else port), Handler)
    except OSError as error:
        if port is not None or error.errno != errno.EADDRINUSE:
            raise
        print(f"Dialogue Editor port {DEFAULT_PORT} is occupied; using a temporary port.", flush=True)
        return ThreadingHTTPServer(("127.0.0.1", 0), Handler)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--raw-only", action="store_true", help="skip the native engine")
    parser.add_argument("--no-build", action="store_true", help="use prepared engine objects")
    parser.add_argument("--no-browser", action="store_true")
    parser.add_argument("--port", type=int, help="override the default loopback port; 0 chooses a free port")
    args = parser.parse_args()
    if not HEADER.is_file():
        raise SystemExit(f"Missing message file: {HEADER}")
    with editor_server(args.port) as server:
        try:
            server.previews = preview_files(HERE.parent.parent)
        except (OSError, ValueError) as error:
            print(f"Preview unavailable: {error}")
            server.previews = {}
        server.audio = AudioBridge()
        if not args.raw_only:
            try:
                server.audio = load_engine(build=not args.no_build)
            except (OSError, ValueError, ImportError, RuntimeError, subprocess.SubprocessError) as error:
                print(f"Native SFX unavailable; keeping editor/raw preview: {error}", flush=True)
        print(f"{len(server.audio.metadata()['mixed'])} mixed SFX / {len(server.previews)} raw previews", flush=True)
        url = f"http://127.0.0.1:{server.server_port}{INDEX}"
        print(f"{url}\nCtrl+C to stop.", flush=True)
        if not args.no_browser:
            sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
            from tool_window import open_tool_window
            open_tool_window(url)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
        finally:
            server.audio.cancel()


if __name__ == "__main__":
    main()
