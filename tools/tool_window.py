"""Open a loopback tool in a separate window when the browser supports it."""
import platform
import shutil
import subprocess
import sys
import webbrowser
from pathlib import Path


def mac_window(url):
    # Ask Launch Services which app handles this URL, including nonstandard installs.
    script = """ObjC.import('AppKit')
    function run(argv) {
        const app = $.NSWorkspace.sharedWorkspace.URLForApplicationToOpenURL($.NSURL.URLWithString(argv[0]))
        return ObjC.unwrap(app.path)
    }"""
    path = subprocess.check_output(
        ["osascript", "-l", "JavaScript", "-e", script, url], text=True, timeout=5
    ).strip()
    app = Path(path).stem
    if app == "Safari":
        script = """on run argv
            tell application "Safari"
                make new document with properties {URL:(item 1 of argv)}
                activate
            end tell
        end run"""
        subprocess.run(["osascript", "-e", script, url], check=True)
    elif app in {"Google Chrome", "Chromium", "Brave Browser", "Microsoft Edge", "Vivaldi", "Firefox"}:
        flag = "-new-window" if app == "Firefox" else "--new-window"
        subprocess.run(["open", "-na", path, "--args", flag, url], check=True)
    else:
        return False
    return True


def windows_window(url):
    shell = shutil.which("powershell.exe")
    if not shell:
        return False
    # Read the registered HTTP handler, then use a known application name.
    query = r"(Get-ItemProperty 'HKCU:\Software\Microsoft\Windows\Shell\Associations\UrlAssociations\http\UserChoice').ProgId"
    handler = subprocess.check_output(
        [shell, "-NoProfile", "-NonInteractive", "-Command", query], text=True, timeout=5
    ).strip().lower()
    apps = {"chromehtml": "chrome.exe", "msedgehtm": "msedge.exe",
            "bravehtml": "brave.exe", "firefoxurl": "firefox.exe"}
    app = next((name for key, name in apps.items() if handler.startswith(key)), None)
    if not app:
        return False
    flag = "-new-window" if app == "firefox.exe" else "--new-window"
    # Pass the URL as standard input, never as PowerShell code.
    command = (f"$ErrorActionPreference='Stop'; $url=[Console]::ReadLine(); "
               f"Start-Process '{app}' -ArgumentList @('{flag}', $url)")
    subprocess.run([shell, "-NoProfile", "-NonInteractive", "-Command", command],
                   input=url + "\n", text=True, check=True, timeout=10)
    return True


def open_tool_window(url):
    try:
        if sys.platform == "darwin" and mac_window(url):
            return True
        if sys.platform == "win32" or "microsoft" in platform.release().lower():
            if windows_window(url):
                return True
    except (OSError, subprocess.SubprocessError, UnicodeError):
        pass
    return webbrowser.open_new(url)
