"""Offline checks for the driver. The stand-in never translates instructions."""
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
import unittest

SCRIPT = Path(__file__).resolve().parents[1] / "scripts/rsp.py"


class DriverTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        script = self.root / "tools/z64-audio-engine/scripts/rsp.py"
        script.parent.mkdir(parents=True)
        script.write_bytes(SCRIPT.read_bytes())
        self.script = script
        self.folder = self.root / "extracted/ntsc-1.0/incbin"
        self.folder.mkdir(parents=True)
        self.text = self.folder / "aspMainText"
        self.text.write_bytes(bytes(range(16)) * 251)
        self.data = self.folder / "aspMainData"
        self.image = bytearray(0x2E0)
        struct.pack_into(">24H", self.image, 16, *(0x1000 + i * 4 for i in range(24)))
        self.data.write_bytes(self.image)
        self.tool = self.root / "stand in"
        self.out = script.parents[1] / "build/generated"

    def invoke(self, action="generate", ok=False):
        result = subprocess.run([sys.executable, str(self.script), action],
                                env=dict(os.environ, RSP_INCBIN="", RSPRECOMP=str(self.tool)),
                                capture_output=True, text=True)
        self.assertEqual(result.returncode == 0, ok, result.stdout + result.stderr)
        return result.stderr

    def fake(self, body):
        self.tool.write_text("#!/bin/sh\n" + body + "\n")
        self.tool.chmod(0o700)

    def test_check_only(self):
        self.invoke("check", True)
        self.assertFalse(self.out.exists())

    def test_missing_and_wrong_size(self):
        self.text.unlink()
        self.assertIn("Missing", self.invoke())
        self.text.write_bytes(b"short")
        self.assertIn("4016 bytes", self.invoke())

    def test_wrong_table(self):
        for value in (0x0FFC, 0x1001, 0x1FB0):
            struct.pack_into(">H", self.image, 16, value)
            self.data.write_bytes(self.image)
            self.assertIn("Invalid jump slot", self.invoke())

    def test_output_and_stale_cleanup(self):
        self.fake("""test -f "$1" || exit 1
echo 'RspExitReason aspMain() { return RspExitReason::ImemOverrun; }' > aspMain.cpp""")
        self.invoke(ok=True)
        self.assertTrue((self.out / "aspMain.cpp").exists())
        cfg = (self.out / "aspMain.toml").read_text()
        self.assertIn('text_offset = 0\n', cfg)
        self.assertIn('0x04001000', cfg)
        self.assertIn('0x1000, 0x1004', cfg)
        self.assertIn('0x105C]', cfg)
        self.assertIn(str(self.text), cfg)
        self.fake("echo 'Unhandled instruction'; exit 0")
        self.assertIn("Unhandled", self.invoke())
        self.assertFalse((self.out / "aspMain.cpp").exists())

    def test_failed_or_partial_translation(self):
        self.fake("exit 7")
        self.assertIn("exit 7", self.invoke())
        self.fake("echo partial > aspMain.cpp")
        self.assertIn("incomplete", self.invoke())
        self.fake("echo 'RspExitReason aspMain() { goto L_1000; return RspExitReason::ImemOverrun; }' > aspMain.cpp")
        self.assertIn("Unresolved", self.invoke())


if __name__ == "__main__":
    unittest.main()
