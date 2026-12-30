# Z64 Audio Engine 1.0 – Stable SFX Foundation

Consolidated 30 December 2026, following development on 28–30 December.
The initial goal was authentic mixed SFX audition in Dialogue Editor.
The selected approach was a native engine backed by original game audio
logic and locally recompiled RSP audio microcode, rather than a library
of pre-rendered effects. This release closes that original goal in Hero
of Blocks, with two reusable local tools. 1.0 is a documentation and
verification milestone, not a change to the audio algorithms.

## Delivered

| Area | State at 1.0 |
| --- | --- |
| Native engine | Original synthesis, envelopes, pitch, vibrato, portamento, Sequence 0, SFX manager and recompiled RSP audio processing, with host memory and scheduling adapters. |
| SFX compatibility | 1,153/1,153 named IDs complete in the default centered dry scan: 947 natural, 201 controlled stops, five silent routes. No blocked catalog ID in that scan. |
| Acoustic specs | All 18 specs, room echo, full/dry/wet output; native 22,050 Hz at spec 16, otherwise 32,000 Hz for centered previews. |
| Playback | Stream stereo PCM directly, without rendering a WAV first. Natural or sustained lifetime, timed stop, release/cut, WAV export. |
| Randomization | Original script variation, seeded host entropy for repeatability, fresh or fixed seeds in SFX Lab. Not the exact console clock or preceding audio buffer. |
| Gameplay presets | 15 presets; 44 Link footstep combinations, speed-dependent volume/pitch and eligible gear layer, representative horse/Dodongo gait and held events. |
| SFX Lab 0.5 | Catalog, sorting, source audition, 1,815 indexed candidate-source links, source-specific Shared With and related-ID subview, bounded Sequence Inspector, export. |
| Dialogue Editor 0.7 | Mixed SFX by symbolic or hexadecimal ID, spec and echo audition controls, fresh seed, raw-preview fallback, independent message editing. |
| HoB Audio Debug 0.1 | In-game SFX Viewer for comparison with the original audio thread. |

The source index combines observed and reviewed candidate paths; it is not
proof that every possible random or contextual branch has been observed.
The Sequence Inspector is read-only, exposing runtime operand bytes,
voice ownership and parameter ranges for one preview. Its stop window is
capped at four seconds and observation at seven seconds total. It is a
technical prototype, not yet a human-friendly arrangement or editing view.

## Evidence and acceptance

- Earlier milestones verified eight RSP commands across 44 tasks on both
  Linux and Apple Silicon, asset transfer, individual decoding, expression
  and sequence fixtures. Later Linux tests verified live/reference PCM
  agreement, sustained release, randomization, gameplay presets and reverb.
- The project owner approved representative in-game versus SFX Lab
  listening with varied acoustic settings on Apple Silicon. Subsequent
  listening confirmed the Spark-family correction and randomized Link
  voices and footsteps. The compatible catalog and source navigation
  were reviewed in practice.
- The owner reviewed Sequence Inspector and confirmed Dialogue Editor 0.7
  playback and its mixer. This is the human acceptance of the original
  workflow goal.
- During consolidation, the Linux x86-64 workspace ran the four native
  Sequence Inspector tests, ten Dialogue Editor Python tests (including
  native HTTP checks), eleven SFX Lab Python tests, and both JavaScript
  regression suites. All passed. SFX Lab included six byte-identical
  host stream/reference comparisons and sustained release parity.
  The cached source index was checked: 1,153 IDs, 1,815 source links,
  947 natural, 201 stopped and five silent.
- The consolidation workspace is a partial checkout with already-built
  host objects and local extracts. It reused those objects; it did not
  repeat a clean end-to-end build on either host. Browser listening was
  performed by the owner on Mac, not by an automated browser suite here.

This supports acoustic parity for the sampled centered sounds and digital
agreement between the host playback paths under matching inputs. It does
not certify byte-identical output against the N64, all seeds, all
simultaneous sources, complete game state, or every scene. The full clean
Apple Silicon/Linux build matrix from the original 1.0 roadmap remains
an outstanding reproducibility check. The stable designation refers to
the accepted HoB SFX workflow, not universal compatibility.

## Everyday workflow

From a full, locally extracted and built Hero of Blocks NTSC 1.0 checkout:

    git pull --ff-only
    python3 tools/sfx-lab/start.py

Or, in a separate terminal:

    python3 tools/dialogue-editor/start.py

The tools use local assets from the game build. SFX Lab prepares its
source index on demand; Dialogue Editor does not require that scan.
Keep the respective server terminal open, and stop it with Ctrl-C.
See [SFX Lab](../../sfx-lab/README.md) and
[Dialogue Editor](../../dialogue-editor/README.md).

For original in-game reference listening, see the
[HoB SFX Viewer](../../../docs/hob/audio-debug.md) and
[Ares launch workflow](ares-playtest.md). Select matching ID, spec and
echo, Full mix in Lab, and compare the same manual stop boundary.

## Reproducible checks

These commands are independent of normal ROM gameplay. Use a full
checkout and the prerequisites in the [README](../README.md); the first
run may build the pinned RSP dependencies. Do not remove the only copy of
your locally extracted assets. The optional clean target removes the
engine's generated build cache only.

    make -C tools/z64-audio-engine test-rsp test-playback test-sustained
    make -C tools/z64-audio-engine test-randomization test-gameplay
    make -C tools/z64-audio-engine test-inspector test-sequence-inspector
    python3 -B tools/sfx-lab/test_lab.py
    Z64_TEST_NATIVE=1 python3 -B -m unittest discover -s tools/dialogue-editor
    node tools/sfx-lab/test_inspector.js
    node tools/dialogue-editor/test_audio_preview.js

The optional full scan takes several minutes:

    make -C tools/z64-audio-engine scan-sfx

Use test-rates for sample-rate and resampling-ceiling checks.
Repeat the documented builds from a clean engine cache on each supported
host when preparing a portable distribution. Keep ROM files, extracted
assets, generated microcode, objects, source indexes and PCM/WAV outputs
local and untracked.

## Deliberately deferred

- Full positional/gameplay audio state and exact console entropy;
  comprehensive event timing, combinations and actor relationships.
- More readable sequence interpretation, parameter curves and timelines,
  Often Played With relationships, workspace/view layout and UX polish.
- Interactive SFX creation/editing as a separate SFX Editor/Maker; SFX Lab
  remains primarily read-only inspection and audition.
- Music Lab and original composition workflows, research into MM format
  compatibility and authorized local import/export, Foundation portability
  and potential public tooling release. No general music-engine support
  or MM compatibility is claimed by this milestone.
- Full clean cross-platform verification and broader regression coverage.

These are future project decisions, not blockers to continuing Hero of
Blocks authoring. No new audio, UI or game-code changes are included in
1.0 consolidation.
