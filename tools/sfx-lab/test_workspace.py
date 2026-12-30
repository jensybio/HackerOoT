"""Asset-free workspace HTTP tests; optional Chromium smoke test.

Run directly with python3 tools/sfx-lab/test_workspace.py.
Set HOB_TEST_BROWSER=1 to run the browser test with Python Playwright;
HOB_CHROMIUM may point to a local Chromium executable.
"""
import importlib.util
import json
import os
from pathlib import Path
import sys
import threading
import types
import unittest
from unittest.mock import patch
from urllib.request import urlopen


# Load the actual launcher/HTTP handler in isolation without importing native
# engine code; this test deliberately tests only presentation and static routes.
spec = importlib.util.spec_from_file_location("sfx_workspace_start", Path(__file__).with_name("start.py"))
start = importlib.util.module_from_spec(spec)
old_path = sys.path[:]
try:
    with patch.dict(sys.modules, {name: types.ModuleType(name) for name in
                    ("playback", "gameplay", "specs", "source_index", "sequence_inspector", "run_task")}):
        spec.loader.exec_module(start)
finally:
    sys.path[:] = old_path


class FixtureServer(start.ThreadingHTTPServer):
    def __init__(self, address, engine):
        super().__init__(address, start.Handler)
        self.catalog = {
            "sounds": [{"id": 0x6880, "name": "NA_SE_VO_TEST_GREETING", "font": 0,
                        "bank": "Voice", "status": "natural", "sources": ["sample"],
                        "presets": [], "sourceEvidence": "dry scan", "sourcePartial": False}],
            "specs": [{"id": i, "name": "Spec " + str(i), "rate": 22050 if i == 16 else 32000}
                      for i in range(18)],
            "sourceMeta": {"sample": {"label": "Synthetic test source", "available": True}},
            "hasScan": True,
        }


class WorkspaceTests(unittest.TestCase):
    def test_ports_and_static_files(self):
        with patch.object(start, "Server", FixtureServer):
            with start.lab_server(None, 0) as first:
                with patch.object(start, "DEFAULT_PORT", first.server_port):
                    with start.lab_server(None) as second:
                        self.assertNotEqual(first.server_port, second.server_port)
                        thread = threading.Thread(target=second.serve_forever, daemon=True)
                        thread.start()
                        try:
                            url = f"http://127.0.0.1:{second.server_port}"
                            for path in ("/", "/style.css", "/app.js", "/workspace.js"):
                                with urlopen(url+path) as response:
                                    self.assertTrue(response.read())
                                    self.assertIn("default-src 'self'", response.headers["Content-Security-Policy"])
                            with urlopen(url+"/api/catalog") as response:
                                self.assertEqual(len(json.load(response)["specs"]), 18)
                        finally:
                            second.shutdown()
                            thread.join()
                    with self.assertRaises(OSError):
                        start.lab_server(None, first.server_port)

    @unittest.skipUnless(os.environ.get("HOB_TEST_BROWSER") == "1", "opt-in browser test")
    def test_browser_workspace(self):
        from playwright.sync_api import sync_playwright, expect
        with FixtureServer(("127.0.0.1", 0), None) as server:
            thread = threading.Thread(target=server.serve_forever, daemon=True)
            thread.start()
            try:
                with sync_playwright() as pw:
                    executable = os.environ.get("HOB_CHROMIUM")
                    browser = pw.chromium.launch(**({"executable_path": executable} if executable else {}))
                    page = browser.new_page(viewport={"width": 1280, "height": 720})
                    errors = []
                    page.on("pageerror", lambda error: errors.append(str(error)))
                    page.goto(f"http://127.0.0.1:{server.server_port}")
                    expect(page.locator("#engineState")).to_contain_text("Engine ready")
                    expect(page.locator("#soundId")).to_have_text("0x6880")
                    page.locator("#specKnob").focus()
                    page.keyboard.press("End")
                    expect(page.locator("#specValue")).to_have_text("Spec 17")
                    page.keyboard.press("ArrowLeft")
                    expect(page.locator("#rate")).to_have_text("22.05 kHz")
                    page.locator("#echoKnob").focus()
                    page.keyboard.press("End")
                    expect(page.locator("#echoValue")).to_have_text("127 / 127")
                    page.locator("#mixKnob").focus()
                    page.keyboard.press("End")
                    expect(page.locator("#mixValue")).to_have_text("Wet")
                    page.locator("#reset").click()
                    expect(page.locator("#mixValue")).to_have_text("Full")
                    expect(page.locator("#echoValue")).to_have_text("0 / 127")
                    page.locator('[data-play-mode="timed"]').click()
                    expect(page.locator("#durationRow")).to_be_visible()
                    page.locator('[data-play-mode="vanilla"]').click()
                    expect(page.locator("#durationRow")).to_be_hidden()
                    page.locator("#seedLock").click()
                    expect(page.locator("#seedValue")).to_be_editable()
                    page.locator("#seedLock").click()
                    expect(page.locator("#seedValue")).not_to_be_editable()
                    page.locator("#columnSplitter").focus()
                    before = page.locator(".library").bounding_box()["width"]
                    page.keyboard.press("ArrowRight")
                    self.assertGreater(page.locator(".library").bounding_box()["width"], before)
                    page.locator("#rowSplitter").focus()
                    before = page.locator(".library").bounding_box()["height"]
                    page.keyboard.press("ArrowDown")
                    self.assertGreater(page.locator(".library").bounding_box()["height"], before)
                    saved = page.evaluate("localStorage.getItem('hob.sfxlab.workspace.v1')")
                    page.reload()
                    expect(page.locator("#engineState")).to_contain_text("Engine ready")
                    self.assertEqual(page.evaluate("localStorage.getItem('hob.sfxlab.workspace.v1')"), saved)
                    for panel in ["library", "monitor", "inspector", "mixer"]:
                        page.locator(f'[data-panel="{panel}"]').click()
                        expect(page.locator("#workspace")).to_have_attribute("data-maximized", panel)
                        page.keyboard.press("Escape")
                        expect(page.locator("#columnSplitter")).to_be_visible()
                    page.locator("#resetWorkspace").click()
                    for width, height in [(1920,1080),(1440,810),(1280,720),(1024,600)]:
                        page.set_viewport_size({"width":width,"height":height})
                        page.wait_for_timeout(100)
                        overflow = page.evaluate("""() => document.documentElement.scrollHeight > innerHeight ||
                                                        document.documentElement.scrollWidth > innerWidth""")
                        self.assertFalse(overflow)
                        for panel in [".library",".current",".inspector",".acoustics"]:
                            expect(page.locator(panel)).to_be_visible()
                    self.assertEqual(errors, [])
                    browser.close()
            finally:
                server.shutdown()
                thread.join()


if __name__ == "__main__":
    unittest.main()
