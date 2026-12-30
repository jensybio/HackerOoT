# Z64 Audio Engine 1.0 – Stable SFX Foundation

A host-side audio research project for Hero of Blocks. Centered SFX
previews now start with a message SFX ID and pass through the game's
request queue, channel selection, Sequence 0 and recompiled audio processor.

Version 1.0 consolidates the verified centered SFX workflow in Hero of
Blocks, including SFX Lab 0.5 and Dialogue Editor 0.7. It is not a
complete emulation of every gameplay audio state or a general music engine.

- [1.0 release and verification](docs/release-1.0.md)
- [Ares playtest workflow](docs/ares-playtest.md)
- [Roadmap and deferred work](docs/roadmap.md)

## Dialogue Editor

[Dialogue Editor 0.7](../dialogue-editor/README.md) previews symbolic or
hexadecimal SFX IDs with the same live PCM engine used in SFX Lab.
It prepares the playback target independently, with the old raw preview
as a fallback. Spec and room echo are audition controls only, not
persisted message data. Launch from the project root:

    python3 tools/dialogue-editor/start.py

## Source Inspector

SFX Lab 0.5 uses a local source index combining a dry scan and reviewed
Sequence 0 selector arrays, including history-dependent voice and
contextual instrument variants. Raw sources are decoded from the built
ADPCM data at their AIFC sample rate; waveform auditions use the native
tables. See [source inspector](docs/source-inspector.md).
The separate read-only [Sequence Inspector](docs/sequence-inspector.md)
observes runtime instructions and voice parameters under the selected
preview settings; it is not an editor.

```sh
make -C tools/z64-audio-engine test-inspector
python3 tools/sfx-lab/start.py
```

## Gameplay presets

Optional caller-side presets provide ongoing Link footsteps (child/adult,
walk/run, eleven surfaces with speed-dependent parameters and random
gear), horse and Dodongo gait rhythms, and animation-derived held-event
durations. They submit native requests, not PCM loops. Vanilla behavior
is unchanged; live rhythmic playback continues until release.

```sh
make -C tools/z64-audio-engine test-gameplay
python3 tools/sfx-lab/start.py
```

See [gameplay presets](docs/gameplay-presets.md) for the source model, IDs,
timing assumptions and limitations.

## Seeded randomization

Sequence 0 now receives deterministic task-boundary entropy in addition to
the original random-call recurrence. Sample choice, pitch and retrigger
timing can vary as dictated by the original scripts. The default engine
seed remains `0x12345678`; SFX Lab 0.3 chooses a fresh seed per play unless
Fixed is selected. The seed models entropy, not the console's exact clock
and preceding audio buffer.

```sh
make -C tools/z64-audio-engine test-randomization
make -C tools/z64-audio-engine scan-sfx
```

The catalog scan observes one default seed, not all possible routes.
The SFX Lab displays the seed used and includes it in WAV filenames.

## Stream SFX without a WAV

From a built NTSC 1.0 checkout on macOS or Linux:

```sh
make -C tools/z64-audio-engine test-playback
make -C tools/z64-audio-engine test-sustained
```

This silent test compares cold and repeated streams with the reference
runner. It prints delivery timings and checks cancellation. Use
`make -C tools/z64-audio-engine playback` to build only the optimized worker.

Optional listening example with ffplay installed:

```sh
python3 -B tools/z64-audio-engine/scripts/playback.py --id 0x6880 --spec "Fever Dream" --echo 96 | ffplay -nodisp -autoexit -f s16le -ar 32000 -ac 2 -i -
```

Use -ar 22050 for spec 16. The CLI writes raw stereo PCM to stdout and
diagnostics to stderr. Browser playback is available in [SFX Lab](../sfx-lab/README.md).
The live API (live=True) follows native sequence lifetime, without a four-second fallback.
SFX Lab uses it by default. See [API, timing and limitations](docs/playback.md).

## Compare 32 kHz and 22.05 kHz SFX

```sh
make -C tools/z64-audio-engine test-rates
code -n tools/z64-audio-engine/build/rendered/rates/
```

Compare the two 08-wind-trap dry files for the original resampling ceiling.
Use 01-hello for pitch and its isolated returns for delay. Spec 0 and
Spec 16 use the same nominal reverb windows at different sample rates.
The suite generates 30 stereo WAVs and rates.csv (timing, peak applied
rate, count of clamp events and largest clamped input).

```sh
make -C tools/z64-audio-engine render-sfx ID=0x2857 SPEC="Low Fidelity" MIX=dry STOP=1.5
```

Spec 16 uses native 22050 Hz synthesis for centered SFX previews, including
dry playback. Other specs, scans and standalone timeline fixtures retain
32000 Hz. These deterministic previews use nominal NTSC task lengths.
See [timing and limitations](docs/development-log/2026-12-29-rates.md).

## Half-rate and single-bus listening tests

```sh
make -C tools/z64-audio-engine test-advanced
code -n tools/z64-audio-engine/build/rendered/advanced/
```

Compare Hello at specs 14, 9 and 7. All three use a 16 kHz return
with different send offsets. Compare with 4 (Fever Dream). Echo is
48 throughout. In 11 and 12 Hello stays dry while Warp In and Warp Out
retain their bus 0 return. The 25 WAVs use 32 kHz stereo output.

```sh
make -C tools/z64-audio-engine list-specs
make -C tools/z64-audio-engine render-sfx ID=0x6880 SPEC="Fever Dream" ECHO=48
```

Names in [spec_names.inc](include/spec_names.inc) are HoB working labels.
Use the numeric IDs for persistent settings. Names are case insensitive and
may change. Spec 16 uses the working name Low Fidelity.
See [routing and checks](docs/development-log/2026-12-29-advanced.md).

## Compare room acoustics

From a built NTSC 1.0 checkout:

```sh
make -C tools/z64-audio-engine test-rooms
code -n tools/z64-audio-engine/build/rendered/rooms/
```

Compare 01-hello-spec-00-full, 06-full and 04-full at the same volume.
All use ECHO=96. The 53 WAVs include five dry references, eight full mixes
per sound and eight isolated returns for Hello. Silence near the end of
some files can be very quiet feedback.

```sh
make -C tools/z64-audio-engine render-sfx ID=0x6880 SPEC=4 ECHO=48 MIX=full
code -n tools/z64-audio-engine/build/rendered/sfx/
```

SPEC selects the scene's reverb model. Supported IDs are 0–17. ECHO controls the room contribution. These previews use centered
playback without gameplay overrides. No scene files are edited.

An explicit SPEC adds the spec, mix and echo to each WAV and CSV name,
e.g. sfx-6880-spec-04-full-048.wav. Changing only STOP or SEED overwrites
the same take. Omitting SPEC keeps the original Spec 0 filenames.
See [model mapping and tail handling](docs/development-log/2026-12-29-rooms.md).

## Listen to Audio Spec 0

```sh
make -C tools/z64-audio-engine test-reverb
code -n tools/z64-audio-engine/build/rendered/reverb/
```

Compare 01-hello-dry, 01-hello-full-096 and 01-hello-wet-096 at the same
volume. The last file isolates the return. Sweep the first three effects
from 000 to 127. Listen for the tail after Wind Trap stops at 1.5 seconds.

```sh
make -C tools/z64-audio-engine render-sfx ID=0x6880 MIX=full ECHO=96
```

Single-ID playback defaults to MIX=full ECHO=0. ECHO sets the room contribution
(0–127). Sequence sends can remain audible at zero. MIX=dry bypasses the buses,
and MIX=wet can yield silence for a zero send. Without SPEC, repeated renders of the same ID
overwrite its WAV and CSV. Catalog scans and older demos stay dry.
See [signal path and tests](docs/development-log/2026-12-29-reverb.md).

## Duration and stop controls

From a built Hero of Blocks NTSC 1.0 checkout, run

```sh
make -C tools/z64-audio-engine test-lifecycle
code -n tools/z64-audio-engine/build/rendered/lifecycle/
```

The first five examples include long sequences and pauses. Compare files
06–09 with their short counterparts to hear the original release after stop.

```sh
make -C tools/z64-audio-engine render-sfx ID=0x2857 STOP=1.5
```

STOP is optional (0.1–9 seconds from file start). By default the renderer
waits for natural completion. Sequences still active after approximately 12 seconds
are replayed with a stop near four seconds. The release can extend beyond
the stop time. See [policy and CSV fields](docs/development-log/2026-12-28-lifecycle.md).

## Oscillator listening tests

With a built NTSC 1.0 checkout, run

```sh
make -C tools/z64-audio-engine test-expansion
code -n tools/z64-audio-engine/build/rendered/synth/ tools/z64-audio-engine/build/rendered/expansion/
```

Open 00-all-waves.wav for the eight oscillator tables at a common cycle
rate. The individual files follow the same order. Run just this part with
`make -C tools/z64-audio-engine demo-synth`.

The expansion folder contains ten dry in-engine SFX examples and source
traces. Listen for a triangle in Message Woman and a sawtooth in Message Man.
Cow Cry starts about 2.77 seconds in. Rain, Sword Charge and Warp Hole
use the default stop and release. See [coverage and playback notes](docs/development-log/2026-12-28-expansion.md).

## Catalog previews and Shared with

From a built Hero of Blocks NTSC 1.0 checkout, run the short listening test.

```sh
make -C tools/z64-audio-engine test-coverage
code -n tools/z64-audio-engine/build/rendered/coverage/
```

Compare the six dry previews in pairs. Each pair shares a sample.
For one ID or the full scan, use

```sh
make -C tools/z64-audio-engine render-sfx ID=0x0810
make -C tools/z64-audio-engine scan-sfx
code -n tools/z64-audio-engine/build/coverage/
```

The scan takes several minutes. It renders temporary PCM for the 1,153
non-dummy IDs, retaining only coverage.csv and shared-with.csv. Filter the
latter by sample symbol to find related IDs. The scan reports natural endings,
controlled stops, verified silent routes and any blocked requests. It includes timing
and late sources from the longer observation pass. The 0.8.6 Linux scan
completed all 1,153 IDs (947 natural, 201 controlled stops, five silent).
This covers the default centered dry preview, not every possible game context.

## Enemy SFX

With the NTSC 1.0 build available, including Soundfont_1.o, run

```sh
make -C tools/z64-audio-engine test-enemy
code -n tools/z64-audio-engine/build/rendered/enemy/
```

This checks Small ADPCM against an independent decoder and produces five
WAV/CSV pairs. Run `make -C tools/z64-audio-engine render-sfx ID=0x3900`
for Dead Hand Bite alone. The earlier regression fixtures retain explicit asset
selection. Single-ID rendering uses the catalog path. See [enemy tests and limits](docs/development-log/2026-12-28-enemy.md).

## Instrument and layered SFX

From a built Hero of Blocks NTSC 1.0 checkout run

```sh
make -C tools/z64-audio-engine test-layered
code -n tools/z64-audio-engine/build/rendered/layered/
```

The six WAV/CSV pairs cover Sword Swing, Decide, Cursor, Wind Trap,
Magic Wind Normal and a second Sword Swing with a different seed.
The same five IDs work with the single-ID renderer, for example

```sh
make -C tools/z64-audio-engine render-sfx ID=0x1801 SEED=42
```

Individual results go to build/rendered/sfx. SEED controls the deterministic
pitch variation for Sword Swing. See [IDs, scope and listening notes](docs/development-log/2026-12-28-layered.md).

## Centered voice previews

From a built NTSC 1.0 checkout run

```sh
make -C tools/z64-audio-engine test-sfx
code -n tools/z64-audio-engine/build/rendered/sfx/
make -C tools/z64-audio-engine render-sfx ID=0x688A
```

The test renders 50 IDs and saves seven WAV/CSV pairs. The single-ID
command also accepts 0x6850–0x6876 or 0x6880–0x688A and writes sfx-XXXX.wav
and its CSV to the same directory. Other routes are rejected. See
[scope and listening notes](docs/development-log/2026-12-28-manager.md).

## Sequence 0

From a built Hero of Blocks NTSC 1.0 checkout run

```sh
make -C tools/z64-audio-engine test-sequence-zero
code -n tools/z64-audio-engine/build/rendered/sequence-zero/
```

Listen for one dry greeting in 01 and two matching greetings in 02. Each WAV
has a CSV of interpreter events and active voices. The isolated test supplies
the voice channel and IO values directly. See [scope and verification](docs/development-log/2026-12-28-sequence-zero.md).

## Sequence expression and timing

Run `make -C tools/z64-audio-engine test-sequence-expression` from the repository root.
Open `build/rendered/sequence-expression` under the tool for eight dry WAVs
and matching CSVs. See [listening notes and checks](docs/development-log/2026-12-28-sequence-expression.md).

## Native sequence playback

From an already built NTSC 1.0 checkout run

```sh
make -C tools/z64-audio-engine test-sequence
```

Open `build/rendered/sequence` inside the tool. Compare 00 (timeline) and
01 (sequence), then listen for a shorter gate in 02, longer sustain in 03,
three attacks in 04 and an overlapping fifth in 05. Compare the spacing in
06, 04 and 07 at 80, 120 and 160 BPM. Each WAV is 3.06 seconds including
silence. The CSVs list instruction offsets and active voices by output frame.
See [scope and verification](docs/development-log/2026-12-28-sequence.md).

## Expression and modulation

From a built NTSC 1.0 checkout run

```sh
make -C tools/z64-audio-engine test-expression
make -C tools/z64-audio-engine render-timeline FILE=tests/timelines/expression.json TRACE=1
```

The test writes eight WAV/CSV pairs to build/rendered/expression inside
the tool. The second command renders the demo into build/rendered/timeline.
See [controls and listening](docs/expression.md) and
[0.5.4 results](docs/development-log/2026-12-28-expression.md).

## First instrument

Use a built NTSC 1.0 checkout. From the repository root run

```sh
make -C tools/z64-audio-engine inspect INSTRUMENT=52
make -C tools/z64-audio-engine test-instrument
make -C tools/z64-audio-engine render-instrument INSTRUMENT=52 NOTE=C4 DURATION=4
make -C tools/z64-audio-engine render-timeline FILE=tests/timelines/ocarina.json
```

See [instrument controls and listening](docs/instruments.md) and
[0.5.3 results](docs/development-log/2026-12-28-instrument.md).

## Timelines

Use the existing NTSC 1.0 build. From the repository root run

```sh
make -C tools/z64-audio-engine test-timeline
make -C tools/z64-audio-engine render-timeline FILE=tests/timelines/voice-demo.json
```

The test writes eleven listening examples including the demo to
`tools/z64-audio-engine/build/rendered/timeline/`. The second command
renders just one timeline. See [events and listening](docs/timeline.md)
and [0.5.2 results](docs/development-log/2026-12-28-timeline.md).

## Native synthesis

From a built NTSC 1.0 checkout with the same prerequisites as test-assets, run

```sh
make -C tools/z64-audio-engine test-voice
make -C tools/z64-audio-engine render-voice FONT=0 EFFECT=136 PITCH=1 VOLUME=1 PAN=64
```

The test produces six HELLO takes for listening. The second command replaces
the selected effect's unsuffixed voice take. See [voice controls and architecture](docs/voice.md)
and [0.5.1 results](docs/development-log/2026-12-28-voice.md).

Version 0.4 renders individual non-looping ADPCM samples at source rate.

## First sound

From a built NTSC 1.0 checkout with the same prerequisites as test-assets, run

```sh
make -C tools/z64-audio-engine test-decode
make -C tools/z64-audio-engine render-sample FONT=0 EFFECT=136
```

The test writes both HELLO WAVs under this tool's build/rendered directory.
The second command renders a single selected slot. See [decoding and listening](docs/decode.md)
and [Linux results](docs/development-log/2026-12-28-decode.md).

## Audio inspector

Use an existing Hero of Blocks NTSC 1.0 build. Keep the 0.2.3 tool cache.
Run from the repository root.

```sh
make -C tools/z64-audio-engine test-assets
make -C tools/z64-audio-engine inspect FONT=0 EFFECT=136
```

Omit EFFECT to list every slot. The inspector reads the built objects directly.
The test also compares the greeting with its AIFC, checks WAV metadata and
round-trips the sample, book and loop through recompiled aspMain.
Use test-decode for the next stage.

See [inspector usage](docs/asset-inspector.md), [ELF reader](docs/elf-reader.md),
[soundfont layout](docs/soundfont-format.md), [memory](docs/native-memory.md)
and [0.3 results](docs/development-log/2026-12-28-assets.md).


## RSP command verification

With the local checkout used for 0.2.1, run from the repository root:

```sh
make -C tools/z64-audio-engine test-rsp
```

Keep the previous build directory. This target reuses the locally generated
aspMain.cpp when available. It fetches the pinned runtime on first use,
builds the runner as needed and runs 44 tasks under a ten-second timeout.
See [command coverage and reference arithmetic](docs/rsp-verification.md).
See [execution and diagnostics](docs/rsp-execution.md). Only use trusted local
sources and extracts. The separate synthetic harness cannot certify aspMain.

## Try the NTSC 1.0 microcode translation

From the repository root with locally extracted NTSC 1.0 assets, Python 3.8+,
Git, CMake 3.20+, Make and a C++20 compiler:

```sh
make -C tools/z64-audio-engine rsp-recomp
```

The first run checks both extracts, downloads the pinned N64Recomp source
and its submodules if needed, builds RSPRecomp and attempts local generation.
No game files are uploaded. An existing executable can be selected with
`RSPRECOMP=/absolute/path/to/RSPRecomp`. See [setup and diagnostics](docs/rsp-toolchain.md).
NTSC generation passed on Apple Silicon. This target does not run C++.

## Run the tests

Use GNU Make and GCC or Clang on a Unix host. Run from the repository root.
No extracted assets are required.

```sh
make -C tools/z64-audio-engine clean
make -C tools/z64-audio-engine layout test
```

The layout report is descriptive. The tests fail on a broken invariant.
Run one group with `test-types`, `test-commands` or `test-effects`.
See [native foundation](docs/native-foundation.md), [function coverage](docs/function-coverage.md)
and [0.1 results](docs/development-log/2026-12-28-native.md).

## Compare with the 0.0 probe

From the repository root, with GNU Make, a native C11 compiler and `nm` on PATH:

```sh
make -C tools/z64-audio-engine probe
```

The probe compiles the original [effects.c](../../src/audio/internal/effects.c)
into an object, lists its unresolved references and runs a separate size report.
It needs no ROM, extracted samples, MIPS toolchain or sound device. It uses
the game's headers and NTSC 1.0 settings. No game code is executed.

A successful exit means the tools ran. Differences in the size report are expected.
Even equal sizes would leave byte order, field offsets and arithmetic to verify.
See the [baseline](docs/development-log/2026-12-28-foundation.md) before interpreting results.
Run `make -C tools/z64-audio-engine clean` before changing compilers or flags.
This removes only the tool's local build directory.

## Research notes

- [Architecture](docs/architecture.md) and [source dependencies](docs/dependencies.md)
- [Audio processor options](docs/rsp-research.md)
- [Building assets](docs/asset-pipeline.md) and [tracing an SFX](docs/sequence-0-analysis.md)
- [Authenticity tests](docs/authenticity.md) and [roadmap](docs/roadmap.md)

All paths in the research notes are relative to the repository root unless
specified otherwise. Keep local extracts, generated microcode and binaries out
of commits. The ROM build remains independent of this tool. Dialogue Editor can still
edit messages when the optional native engine is unavailable.
