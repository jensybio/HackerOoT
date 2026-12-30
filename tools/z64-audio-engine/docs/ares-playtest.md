# Ares playtest workflow (HoB, macOS)

Validated by the project owner using Ares v148 on Apple Silicon,
30 December 2026. This is a local launch recipe, not a dependency of the
audio engine and not an emulator source patch.

## Pull, build, play

From the root of the Hero of Blocks checkout in the VS Code terminal:

    ARES="$HOME/Desktop/Spillutvikling/HoB/ares-v148/ares.app/Contents/MacOS/ares"
    git pull --ff-only &&
      make -j"$(sysctl -n hw.logicalcpu)" VERSION=ntsc-1.0 &&
      "$ARES" --no-file-prompt --setting Audio/Latency=60 --setting Video/NativeFullScreen=true "$PWD/build/ntsc-1.0/hackeroot-ntsc-1.0.z64"

Replace ARES with the executable path for another installation. The
conditional chain avoids launching an older ROM if pull or build fails.
The setting overrides use the names reported by the installed version.

- --no-file-prompt suppresses the optional extra 64DD ROM prompt.
- Audio/Latency=60 increases the buffer from the original 20 ms setting;
  listening confirmed that the audible glitches were resolved in the
  tested setup. This trades lower glitch risk for more buffering.
- Video/NativeFullScreen=true enables the macOS fullscreen route.
  Enter fullscreen after the game loads using the green window button
  or the configured ToggleFullscreen hotkey (Tab in the owner's setup).
  Set that hotkey in Ares once if it is not already configured.
- Do not use --fullscreen or --pseudofullscreen in the standard launch
  command: both were tested with incorrect scaling/cropping.
- Leaving native fullscreen may still leave the image incorrectly
  cropped and the cursor unavailable. Relaunch the app if necessary.
  This issue remains open; no fix to Ares itself is included.

Keep other settings at their existing known-good values (Metal renderer,
SDL audio, 48 kHz, audio blocking enabled, dynamic audio disabled). The
settings can be applied through the app if desired; the launch recipe
does not require replacing the user's settings.bml or controller mapping.

## Settings discovery

    "$ARES" --version
    "$ARES" --help
    "$ARES" --dump-all-settings | grep -Ei 'audio|video|latency|sync|frequency|dynamic'

To find the installed bundle on macOS:

    mdfind 'kMDItemFSName == "ares.app"c'

For the in-game listening reference, follow the
[HoB Audio Debug SFX Viewer guide](../../../docs/hob/audio-debug.md).
