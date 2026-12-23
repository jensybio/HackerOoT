"""Serve only the editor and its message header on loopback."""
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import webbrowser

HERE = Path(__file__).resolve().parent
HEADER = HERE.parent.parent / "assets/text/message_data.h"
INDEX = "/tools/dialogue-editor/index.html"
SEGMENTS = HERE.parent.parent / "extracted/ntsc-1.0/baserom"
FILES = {
    "/font.i4": (SEGMENTS / "nes_font_static", "application/octet-stream"),
    "/boxes.i4": (SEGMENTS / "message_static", "application/octet-stream"),
    INDEX: (HERE / "index.html", "text/html"),
    "/assets/text/message_data.h": (HEADER, "text/plain"),
}


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        if self.headers.get("Host") != f"127.0.0.1:{self.server.server_port}":
            return self.send_error(403)
        if self.path not in FILES:
            return self.send_error(404)
        path, mime = FILES[self.path]
        try:
            body = path.read_bytes()
        except OSError:
            return self.send_error(404)
        self.send_response(200)
        self.send_header("Content-Type", mime + ("; charset=utf-8" if mime.startswith("text") else ""))
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)


if __name__ == "__main__":
    if not HEADER.is_file():
        raise SystemExit(f"Missing message file: {HEADER}")
    with ThreadingHTTPServer(("127.0.0.1", 0), Handler) as server:
        url = f"http://127.0.0.1:{server.server_port}{INDEX}"
        print(f"{url}\nCtrl+C to stop.", flush=True)
        webbrowser.open(url)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
