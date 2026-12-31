"""Check OS-specific commands without launching desktop apps on the test host."""
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
import tool_window


class WindowTests(unittest.TestCase):
    url = "http://127.0.0.1:38473/tools/dialogue-editor/index.html"

    @patch("tool_window.sys.platform", "darwin")
    @patch("tool_window.subprocess.run")
    @patch("tool_window.subprocess.check_output")
    def test_mac_default_browser(self, lookup, run):
        lookup.return_value = "/Applications/Google Chrome.app\n"
        self.assertTrue(tool_window.open_tool_window(self.url))
        run.assert_called_once_with(
            ["open", "-na", lookup.return_value.strip(), "--args", "--new-window", self.url],
            check=True,
        )
        lookup.return_value = "/Applications/Safari.app"
        self.assertTrue(tool_window.open_tool_window(self.url))
        self.assertIn("make new document", run.call_args.args[0][2])
        self.assertEqual(run.call_args.args[0][-1], self.url)

    @patch("tool_window.sys.platform", "darwin")
    @patch("tool_window.webbrowser.open_new")
    @patch("tool_window.subprocess.check_output", side_effect=OSError)
    def test_missing_desktop_handler(self, lookup, fallback):
        tool_window.open_tool_window(self.url)
        fallback.assert_called_once_with(self.url)

    @patch("tool_window.platform.release", return_value="5.15-microsoft-standard-WSL2")
    @patch("tool_window.sys.platform", "linux")
    @patch("tool_window.shutil.which", return_value="powershell.exe")
    @patch("tool_window.subprocess.check_output", return_value="MSEdgeHTM")
    @patch("tool_window.subprocess.run")
    def test_wsl_edge(self, run, lookup, which, release):
        self.assertTrue(tool_window.open_tool_window(self.url))
        command = run.call_args.args[0][-1]
        self.assertIn("msedge.exe", command)
        self.assertIn("--new-window", command)
        self.assertEqual(run.call_args.kwargs["input"], self.url + "\n")
