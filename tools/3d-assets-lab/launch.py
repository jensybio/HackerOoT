"""Launch 3D Assets Lab 0.0.7.8.3 on a loopback-only browser workspace."""
import argparse
import base64
import hashlib
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
from pathlib import Path
import re
from urllib.parse import urlsplit, parse_qs
import sys

from lab import ROOT, REPO
from extractor.library import discover
from preview_dependencies import install_three, FILES
from viewer_backend import BuildCache, ModelCaches, DEFAULT_KEY

WEB = ROOT / "workspace"
STATIC = {"/": ("index.html", "text/html"), "/style.css": ("style.css", "text/css"),
          "/workspace.js": ("workspace.js", "text/javascript"), "/app.js": ("app.js", "text/javascript"),
          "/characters.js": ("characters.js", "text/javascript"),
          "/library.js": ("library.js", "text/javascript"),
          "/preview.js": ("preview.js", "text/javascript"),
          "/playback.js": ("playback.js", "text/javascript"),
          "/skeleton.js": ("skeleton.js", "text/javascript"),
          "/navigation.js": ("navigation.js", "text/javascript")}
IMPORTMAP = re.search(rb'<script type="importmap">(.*?)</script>', (WEB / "index.html").read_bytes(), re.S)
MAP_HASH = base64.b64encode(hashlib.sha256(IMPORTMAP.group(1)).digest()).decode()


class Server(ThreadingHTTPServer):
    daemon_threads = True
    def __init__(self, address, vendor, cache):
        super().__init__(address, Handler)
        self.vendor, self.cache = Path(vendor), cache
        self.models = ModelCaches(cache, REPO)


class Handler(BaseHTTPRequestHandler):
    def trusted(self):
        host = f"127.0.0.1:{self.server.server_port}"
        return self.headers.get("Host") == host and self.headers.get("Origin", f"http://{host}") == f"http://{host}"

    def send_data(self, data, kind, status=200):
        self.send_response(status)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        # GLTFLoader fetches embedded images from browser-local blob URLs.
        self.send_header("Content-Security-Policy", f"default-src 'self'; script-src 'self' 'sha256-{MAP_HASH}'; style-src 'self'; img-src 'self' blob: data:; connect-src 'self' blob:; object-src 'none'; frame-ancestors 'none'; base-uri 'none'")
        self.end_headers()
        self.wfile.write(data)

    def json(self, data, status=200):
        self.send_data(json.dumps(data).encode(), "application/json", status)

    def do_GET(self):
        if not self.trusted():
            return self.json({"error": "Loopback only"}, 403)
        url = urlsplit(self.path)
        if url.path == "/api/library":
            try:
                index = discover(REPO)
                self.server.models.register(index)
                return self.json(index)
            except (OSError, ValueError) as exc:
                return self.json({"error": str(exc)}, 500)
        key = parse_qs(url.query).get("model", [DEFAULT_KEY])[0]
        if url.path == "/api/status":
            try:
                return self.json(self.server.models.status(key))
            except KeyError:
                return self.json({"error": "Unknown or unsupported model"}, 404)
        if url.path == "/api/model.glb":
            try:
                generation = parse_qs(url.query)["generation"][0]
                cache = self.server.models.get(key)
                current = cache.current
                if not current or generation != current["generation"]:
                    return self.json({"error": "Asset generation no longer current"}, 404)
                return self.send_data(cache.model_path(generation).read_bytes(), "model/gltf-binary")
            except (KeyError, OSError, ValueError):
                return self.json({"error": "Model unavailable"}, 404)
        if url.path in STATIC:
            name, mime = STATIC[url.path]
            return self.send_data((WEB / name).read_bytes(), mime + "; charset=utf-8")
        if url.path.startswith("/vendor/"):
            name = url.path.removeprefix("/vendor/")
            if name in FILES and name.endswith(".js"):
                return self.send_data((self.server.vendor / name).read_bytes(), "text/javascript; charset=utf-8")
        return self.json({"error": "Not found"}, 404)

    def do_POST(self):
        if not self.trusted() or self.headers.get("Origin") != f"http://127.0.0.1:{self.server.server_port}":
            return self.json({"error": "Loopback origin required"}, 403)
        url = urlsplit(self.path)
        if url.path not in ("/api/open", "/api/rebuild"):
            return self.json({"error": "Not found"}, 404)
        if self.headers.get("Content-Length", "0") != "0":
            return self.json({"error": "Expected empty request"}, 400)
        key = parse_qs(url.query).get("model", [DEFAULT_KEY])[0]
        try:
            data, code = self.server.models.request(key, force=url.path == "/api/rebuild")
            return self.json(data, code)
        except KeyError:
            return self.json({"error": "Unknown or unsupported model"}, 404)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=38473)
    parser.add_argument("--no-browser", action="store_true")
    args = parser.parse_args()
    vendor = install_three()
    cache = BuildCache()
    try:
        server = Server(("127.0.0.1", args.port), vendor, cache)
    except OSError:
        if args.port != 38473:
            raise
        server = Server(("127.0.0.1", 0), vendor, cache)
    url = f"http://127.0.0.1:{server.server_port}/"
    print(f"3D Assets Lab 0.0.7.8.3 — {url}", flush=True)
    cache.request()
    if not args.no_browser:
        sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
        from tool_window import open_tool_window
        open_tool_window(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == "__main__":
    main()
