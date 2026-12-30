"""Workspace checks. Opt into the browser test with HOB_TEST_BROWSER=1.

Requires Python Playwright and its Chromium installation (or set
HOB_CHROMIUM to a local Chromium executable). Uses temporary messages only.
"""
import json
import os
from pathlib import Path
import tempfile
import unittest
from unittest.mock import patch

import start
from audio_bridge import AudioBridge
from test_audio_bridge import FakeEngine, Harness


def definition(ident, *pages):
    body = "\nBOX_BREAK\n".join(f'"{page}"' for page in pages)
    return (f"DEFINE_MESSAGE({ident}, TEXTBOX_TYPE_BLUE, TEXTBOX_POS_VARIABLE,\n"
            f"MSG(/* MISSING */), MSG(\n{body}\n), MSG(), MSG())\n")


class WorkspacePortTests(unittest.TestCase):
    def test_temporary_port_and_collision_fallback(self):
        with start.editor_server(0) as first:
            self.assertGreater(first.server_port, 0)
            with patch.object(start, "DEFAULT_PORT", first.server_port):
                with start.editor_server() as second:
                    self.assertNotEqual(first.server_port, second.server_port)
                with self.assertRaises(OSError):
                    start.editor_server(first.server_port)


@unittest.skipUnless(os.environ.get("HOB_TEST_BROWSER") == "1", "opt-in browser test")
class WorkspaceBrowserTests(unittest.TestCase):
    def test_workspace_and_message_workflow(self):
        from playwright.sync_api import sync_playwright, expect
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            header = root / "custom.h"
            header.write_text(definition("0x0170", *[f"Page {n}" for n in range(1, 21)]) +
                              definition("0x7500", "Single message"))
            segments = root / "ntsc-1.0" / "baserom"
            segments.mkdir(parents=True)
            (segments.parent / "text").mkdir()
            (segments.parent / "text/message_data.h").write_text("DEFINE_MESSAGE(0x7501, ...)")
            files = {**start.FILES, "/assets/text/message_data.h": (header, "text/plain")}
            original_catalog = start.catalog
            def fixture_catalog(previews, audio=None):
                data = json.loads(original_catalog(previews, audio))
                data["sounds"] = ["NA_SE_VO_TEST_GREETING"]
                return json.dumps(data).encode()
            with patch.multiple(start, HEADER=header, SEGMENTS=segments, FILES=files,
                                catalog=fixture_catalog):
                harness = Harness(AudioBridge(FakeEngine(), {0: "Default", 4: "Echo"}))
                try:
                    with sync_playwright() as pw:
                        executable = os.environ.get("HOB_CHROMIUM")
                        browser = pw.chromium.launch(**({"executable_path": executable} if executable else {}))
                        page = browser.new_page(viewport={"width": 1280, "height": 720})
                        errors = []
                        page.on("pageerror", lambda error: errors.append(str(error)))
                        page.goto(harness.url + start.INDEX)
                        expect(page.locator("#editor")).to_have_value("Page 1")
                        expect(page.locator("#pages button")).to_have_count(20)
                        page.locator("#pages button").last.click()
                        expect(page.locator("#editor")).to_have_value("Page 20")
                        page.locator("#editor").fill("Updated page")
                        page.locator("#audioTab").click()
                        page.locator("#sound").select_option("NA_SE_VO_TEST_GREETING")
                        page.locator("#codeTab").click()
                        expect(page.locator("#code")).to_contain_text("Updated page")
                        expect(page.locator("#code")).to_contain_text("SFX(NA_SE_VO_TEST_GREETING)")
                        page.locator("#textTab").click()
                        expect(page.locator("#editor")).to_have_value("Updated page")
                        page.locator("#undo").click()
                        page.locator("#addPage").click()
                        expect(page.locator("#pages button")).to_have_count(21)
                        page.locator("#editor").fill("Added page")
                        page.locator("#removePage").click()
                        expect(page.locator("#pages button")).to_have_count(20)
                        page.locator("#saveCurrent").click()
                        expect(page.locator("#dirtyCount")).to_have_text("0 ulagret")
                        self.assertIn("Updated page", header.read_text())
                        page.locator("#messageSearch").fill("Single")
                        expect(page.locator(".message-row")).to_have_count(1)
                        page.locator(".message-row").click()
                        expect(page.locator("#pages button")).to_have_count(1)
                        expect(page.locator("#addPage")).to_be_enabled()
                        expect(page.locator("#removePage")).to_be_disabled()
                        page.locator("#codeTab").click()
                        page.locator("#paste").click()
                        page.locator("#importSource").fill(definition("0x7500", "Imported").strip())
                        page.locator("#applyImport").click()
                        expect(page.locator("#editor")).to_have_value("Imported")
                        page.locator("#undo").click()
                        expect(page.locator("#editor")).to_have_value("Single message")
                        page.locator("#messageSearch").fill("")
                        page.locator("#range").select_option(str(0x7500))
                        expect(page.locator('[data-id="0x7501"]')).to_be_disabled()
                        page.locator("#hideVanilla").check()
                        expect(page.locator('[data-id="0x7501"]')).to_have_count(0)
                        page.locator("#splitter").focus()
                        before = page.locator("#topWorkspace").bounding_box()["height"]
                        page.keyboard.press("ArrowDown")
                        self.assertGreater(page.locator("#topWorkspace").bounding_box()["height"], before)
                        ratio = page.evaluate("localStorage.getItem('hob.dialogue.workspace.split')")
                        self.assertIsNotNone(ratio)
                        page.reload()
                        expect(page.locator("#editor")).to_be_visible()
                        self.assertEqual(page.evaluate("localStorage.getItem('hob.dialogue.workspace.split')"), ratio)
                        page.locator('[data-panel="monitor"]').click()
                        expect(page.locator("#workPanel")).to_be_hidden()
                        page.keyboard.press("Escape")
                        expect(page.locator("#workPanel")).to_be_visible()
                        page.locator("#resetWorkspace").click()
                        for width, height in [(1920,1080),(1440,810),(1280,720),(1024,600)]:
                            page.set_viewport_size({"width":width,"height":height})
                            page.wait_for_timeout(100)
                            metrics = page.evaluate("""() => {
                                const c = document.querySelector('#preview').getBoundingClientRect();
                                const s = document.querySelector('.stage').getBoundingClientRect();
                                return {ratio:c.width/c.height, fits:c.width<=s.width+1 && c.height<=s.height+1,
                                    scroll:document.documentElement.scrollHeight>innerHeight ||
                                           document.documentElement.scrollWidth>innerWidth};
                            }""")
                            self.assertAlmostEqual(metrics["ratio"], 4/3, places=2)
                            self.assertTrue(metrics["fits"])
                            self.assertFalse(metrics["scroll"])
                        self.assertEqual(errors, [])
                        browser.close()
                finally:
                    harness.close()
