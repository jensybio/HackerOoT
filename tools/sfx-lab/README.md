# SFX Lab 0.6 — Workspace

A local front end for Z64 Audio Engine in Hero of Blocks. Uses the locally
built game assets; no audio downloads, exported banks or pre-rendered WAV
library are required.

## Start

From the repository root, with the usual NTSC 1.0 game build and extracted
audio assets available:

```sh
python3 tools/sfx-lab/start.py
```

The launcher prepares both playback runners and waveform audition tables,
creates the local source index if needed, starts a loopback-only Python
server and opens the default browser. The first index scan may take a few minutes. If the browser does not open, use the
printed URL. Keep the terminal open; Ctrl-C shuts the server down.
Use `--no-browser` for manual opening. The default loopback port is 38472
so browser layout preferences persist across normal launches. If occupied, a
temporary port is chosen; pass `--port N` to choose another stable origin
or `--port 0` for a free port.
No npm packages or external web service are needed. A recent browser with
Web Audio and streamed fetch support is required.

## Workspace

The four panels fill the viewport: Library upper left, Selected Sound upper
right, Inspector lower left and Acoustic Environment lower right. The
library, monitor settings, Inspector content and mixer scroll independently.
Drag either divider, or focus it and use arrows (Shift for a bigger step),
Home/End or double-click to reset. The splits are stored per browser origin.
Maximize a panel using its button or double-click its header; Escape restores
the four-panel view. Reset Workspace restores layout only.

- Selected Sound contains the existing Play/Stop/Repeat transport, clock,
  progress, Master volume, WAV export, Playback Mode and conditional
  duration/preset. Lock Seed to reproduce the displayed take; unlock for
  fresh random seeds. Master volume remains browser-only, not WAV gain.
- Audio Spec (18 positions), Room Echo (0–127) and Mix (Dry/Full/Wet) are
  stepped rotary controls. Drag vertically, use the scroll wheel, arrows,
  Page Up/Down, Home/End or double-click to restore each default. The
  grouped acoustic Reset restores Spec 0, Echo 0 and Full.
- Stereo Output shows pre-master PCM **peak** levels on a −60 to 0 dBFS
  scale, with a short peak hold and decay. The meter uses decoded native
  stereo samples in short windows timed to scheduled Web Audio playback,
  including raw-source auditions. It does not measure individual buses,
  clipping inside the original DSP, or the user's output device level.
  WAV capture and the audio graph are unchanged.
- Specs, echo and mix still apply on the next play. During playback the
  mixer indicates pending changes and raw audition bypass. No live mixing
  or new dry/wet blend is introduced.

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
- Inspector lists indexed sources by their actual AIFC filename or waveform
  name, including reviewed random, alternating and contextual variants.
  Press the small Play button for one raw source; select the source label
  to reveal only IDs sharing that source. Play a related SFX directly or
  open its source subview with the row label. Back restores the selected
  source in the main Inspector without changing the Library selection.
  Related SFX play in Vanilla mode with current spec/echo/mix/seed;
  the selected shared sample is not forced. Raw source playback bypasses
  these settings, plays the full sample once at its AIFC rate, and duplicates
  the mono PCM in the stereo transport. Synthetic waveforms audition at 250 Hz.
  Use the main Stop button or the active inline button to stop a preview.
  Only one preview plays at once; Repeat applies to Library playback only.
- WAV exports the last complete take at its native rate, without browser
  volume scaling. Capture is retained up to 120 seconds; longer playback
  continues but disables export of that take. A timed preview enables
  deliberate finite export. The file is assembled in memory only on export.

## Sequence Inspector

The icon rail switches between Source Inspector and Sequence Inspector,
preserving source selection and Shared With navigation. Both inspect the
current Library selection (or the explicitly opened related SFX).
Click Analyze to capture one bounded run with the displayed seed, current
acoustic settings and, for the Library selection, the current gameplay
preset or timed stop. No audio is played by the analysis. The captured
run can be auditioned with its settings, independently of later edits to
the playback controls. A sustained run is stopped after at most four
seconds, with up to seven seconds total observation including its tail.
The first startup after an engine change may rebuild the source index.

Channels and layers show observed sources, raw source auditions, actual
parameter ranges, and voice allocations (physical slots can be reused).
Instructions are grouped by their runtime address, opcode and operands,
in order of first execution; counts and first/last times are retained.
This is not a full chronological timeline or a sequence editor. Raw
operand bytes and their selected interpretations are separate from
observed playback parameter values. See
[sequence inspector](../z64-audio-engine/docs/sequence-inspector.md).

## Source index

The first startup creates `build/coverage/source-index.json` in the
engine folder. It combines a bounded dry scan of all IDs with reviewed
source-selector tables from the pinned Sequence 0 object and soundfonts.
The asset/runner fingerprint invalidates it when the audio snapshot
changes. Delete the index to force a fresh scan. No derived PCM files
are written. An indexed source is a candidate source, not a guarantee
it is used in each playback; contextual/history-dependent sources may
not be reachable from an isolated preview. Unexpected new observations
from ordinary SFX playback are added to the session index, not used to
replace it. Gameplay preset layers are excluded from this intrinsic
source graph. See [source inspector](../z64-audio-engine/docs/source-inspector.md).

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
the original PCM. No persistent mixer or editing yet.

## Verification

After preparing the engine, run:

```sh
make -C tools/z64-audio-engine test-inspector test-sequence-inspector
python3 -B tools/sfx-lab/test_lab.py
# Optional, if Node is installed:
node tools/sfx-lab/test_inspector.js
node tools/sfx-lab/test_workspace.js
# Asset-free static/port check; opt-in browser smoke via HOB_TEST_BROWSER=1:
python3 tools/sfx-lab/test_workspace.py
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
0.4 Linux: 1,153 indexed IDs, 1,815 source links, 10 HTTP tests, raw PCM
at 12/20/32 kHz, ADP5 fixture and eight waveform auditions. The dependency-free
JavaScript state tests passed. Actual browser scheduling, listening and
download verification on Apple Silicon remain pending; the local Chromium
executable was unavailable.
