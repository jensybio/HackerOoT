# SFX Lab 0.3.1 — Gameplay Presets

A local front end for Z64 Audio Engine in Hero of Blocks. Uses the locally
built game assets; no audio downloads, exported banks or pre-rendered WAV
library are required.

## Start

From the repository root, with the usual NTSC 1.0 game build and extracted
audio assets available:

```sh
python3 tools/sfx-lab/start.py
```

The launcher prepares the playback runner, starts a loopback-only Python
server and opens the default browser. If the browser does not open, use the
printed URL. Keep the terminal open; Ctrl-C shuts the server down.
Use `--no-browser` for manual opening or `--port 8765` for a fixed port.
No npm packages or external web service are needed. A recent browser with
Web Audio and streamed fetch support is required.

## Preview

- Search by name, original symbol or ID; filter by SFX bank. Arrow keys
  in the list select sounds, Space toggles playback, double-click plays.
  Click Scan to cycle ascending, descending and original ID order.
- Vanilla (default) follows the original sequence lifetime. Timed sends a
  stop after 0.1–60 seconds. Stop releases the source and lets the room tail
  finish; a second Stop cuts immediately. Selecting another ID cuts the
  previous sound. Repeat starts a fresh take only after
  automatic completion, never after manual Stop.
- Gameplay is available on IDs with reviewed presets. Choose a gait or held
  gameplay event. Link walk/run presets use child/adult source IDs, native
  speed-dependent pitch/volume and random gear sounds. Rhythms run until
  Stop; held events release after their nominal duration and preserve the
  original tail. These are representative centered gameplay previews, not
  full actor simulations. Preset keys are included in exported filenames.
- Random seed (default) chooses a new unsigned 32-bit seed for each play,
  including Repeat. Fixed uses the displayed seed (hex or decimal); switch
  to Fixed to reproduce a random take with the same playback settings and
  stop boundary. Exports include the seed in their filename.
- Select any of the 18 Audio Specs; the displayed sample rate is 22050 Hz
  for Spec 16 and 32000 Hz otherwise. Room Echo ranges from 0 to 127.
  Dry is the direct mix, Full combines direct and reverb/monitor output,
  Wet isolates the effect return (which may be silent).
- Inspect sample names, synthetic waveforms and other IDs sharing a source.
  The list uses the optional local dry scan plus sources observed during
  this session; it is not an exhaustive dependency graph.
- WAV exports the last complete take at its native rate, without browser
  volume scaling. Capture is retained up to 120 seconds; longer playback
  continues but disables export of that take. A timed preview enables
  deliberate finite export. The file is assembled in memory only on export.

A previous coverage scan enables initial source and status information.
Generate or refresh it if desired (can take several minutes):

```sh
make -C tools/z64-audio-engine scan-sfx
```

Restart SFX Lab after refreshing the scan or changing/rebuilding game assets.
Without the scan, all SFX IDs are still available and sources appear after
successful playback. Scan results are dry-preview observations, not proof
of in-game authenticity. The five verified silent IDs are valid, complete previews without sources.
Refresh older coverage scans after upgrading to engine 0.8.8. Unexpected
unsupported routes still report a playback error.
The scan uses the fixed default engine seed; its status and sources are
bounded dry-preview observations, not exhaustive across random seeds.
Scan status does not set the live duration.

## Audio architecture

The browser requests one isolated native-engine stream. The local service
delivers stereo LE16 PCM in NDJSON packets and reports source names at
completion. The browser schedules Web Audio buffers against its own clock
with an initial 75 ms cushion and short lookahead. The server paces live
PCM near real time; volume and Cut act immediately in the browser. Stop
sends a native release command, so the buffered audio and original tail
remain audible. Spec, Echo and mix are captured at playback start.
They do not change a running engine instance. Cold asset discovery or a
timing underrun can cause gaps; the interface reports recovered gaps.
The browser's output device may resample the audio; the WAV export retains
the original PCM. No persistent mixer, raw-sample solo, editing or in-game
reference comparison yet.

## Verification

After preparing the engine, run:

```sh
python3 -B tools/sfx-lab/test_lab.py
```

Linux integration tests passed on the local Hero of Blocks assets:
1,153 catalog IDs, 18 specs, cancellation, invalid parameters, foreign
origin rejection and six byte-identical reference comparisons (including
Fever Dream, low sample rate, silent wet, synthetic Cursor, layered Dead
Hand and sustained Wind Trap). First PCM arrived in 47–204 ms after
request for those tests; excludes the browser cushion and audio device.
Engine 0.8.6 also passed all eight formerly blocked/empty routes in
dry and Fever Dream full mix (16 byte-identical HTTP comparisons).
Engine 0.8.7 passed live HTTP release after five seconds, timed, silent
and natural completion comparisons, and immediate cancellation.
The JavaScript syntax check passed. Actual browser scheduling, listening
and download verification on Apple Silicon remain pending; Chromium was
not installed in the test environment.
