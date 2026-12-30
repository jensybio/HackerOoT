# Roadmap

The rows preserve milestone evidence, including historical pending checks.
1.0 closes the centered SFX workflow for HoB; see the
[release record](release-1.0.md) for what has and has not been verified.
Keep the engine independent of the ROM build.

| Version | Milestone | Exit test |
| --- | --- | --- |
| 0.0 | Research and project foundation | Compile effects.c separately, inventory missing symbols and measure host sizes. |
| 0.1 | Native foundation | Verify widths and serialized layouts, then run one isolated effects calculation against a reference. |
| 0.2.1 | RSP recompilation | Generate and inspect aspMain.cpp from local NTSC extracts. Passed on Apple Silicon. |
| 0.2.2 | First RSP execution | Isolate runtime and memory. Generated tasks passed on Linux and Apple Silicon. |
| 0.2.3 | Command verification and stabilization | Eight commands and 44 tasks passed on Linux and Apple Silicon. |
| 0.3 | Memory and assets | Inspect font 0, reject invalid offsets and transfer greeting through aspMain. Passed on Linux and Apple Silicon. |
| 0.4 | First sound | Verified HELLO against two decoders on Linux. Listening passed. Mac digest pending. |
| 0.5.1 | Native synthesis | Verify one dry stereo voice, pitch, volume and pan. Linux passed and Mac listening confirmed. |
| 0.5.2 | Voice lifecycle | Verify ADSR, loop state at effect 67, explicit stop and overlapping voices. Linux passed and Mac listening confirmed. |
| 0.5.3 | First instrument | Verify pitch, envelope pairs and polyphony with instrument 52. Linux tests and Mac listening passed. |
| 0.5.4 | Expression and modulation | Verify bends, vibrato, non-tempo glide and transparent trace. Linux passed and Mac listening confirmed. |
| 0.6.1 | Native sequence playback | Seven dry ocarina fixtures and exact timeline control on Linux. Mac listening passed. |
| 0.6.2 | Sequence expression and timing | Eight dry fixtures passed on Linux including 24 pulses across two tempo changes. Mac listening passed. |
| 0.6.3 | Sequence 0 | Reviewed object, 16 channels, sequence writes and controlled greeting passed on Linux. Mac listening passed. |
| 0.7.1 | Native SFX manager | 50 centered voice IDs, shared dispatch and explicit stop passed on Linux. Mac listening passed. |
| 0.7.2 | Instrument and layered SFX | Five additional IDs, synthetic square wave, seeded variation and sustained wind stop passed on Linux. Mac listening confirmed Decide and Cursor. Sword and wind comparisons remain tentative. |
| 0.7.3 | Soundfont 1 and Small ADPCM | Five enemy IDs across the index boundary and 86 streams passed on Linux. Mac listening confirmed shared Dead Hand layers. |
| 0.7.4 | SFX coverage | Linux scan of 1,153 IDs produced 787 previews ending in silence, 313 with tails and 53 blocked. Reverse index verified. Mac listening pending. |
| 0.7.5 | Expanded SFX and oscillator demos | Linux scan verified 821 quiet endings, 324 tails, five empty routes and three guarded font selectors. Mac listening pending. |
| 0.7.6 | SFX playback lifecycle | Linux verified 944 natural endings, 201 controlled stops, five empty routes and three guarded selectors. Mac listening pending. |
| 0.8.0 | Native reverb | Audio Spec 0, seven Linux dry/full/wet comparisons passed. Mac listening confirmed. |
| 0.8.1 | Reverb expansion | Eight full-rate SFX models across twelve specs, with filtering and stereo crossfeed. Mac listening confirmed. |
| 0.8.2 | Advanced reverb | Half-rate feedback and single-bus routing tested on Linux. Mac listening confirmed. |
| 0.8.3 | Variable sample rate | Spec 16 native 22050 Hz SFX. Nine paired Linux checks passed. Mac listening pending. |
| 0.8.4 | Playback foundation | Isolated optimized PCM streams, reference comparison, cancellation and timing. |
| SFX Lab 0.1 | Preview UI | Local HTTP PCM streaming, 1,153 catalog IDs, 18 specs and six byte-identical Linux comparisons passed. Later Mac listening approved in the HoB reference test. |
| HoB Audio Debug 0.1 | In-game reference | SFX Viewer with all 18 specs and 1,153 named IDs; host control-flow checks passed. ROM build and representative listening passed on Apple Silicon. See [audio-debug](../../../docs/hob/audio-debug.md). |
| 0.8.5 | Authenticity | Representative controlled in-game listening approved on Apple Silicon; finite sustained previews differ from game lifecycle. |
| 0.8.6 | Full SFX compatibility | 1,153/1,153 centered dry routes completed on Linux: 947 natural, 201 controlled stops, five silent. Subsequent Mac compatibility checks approved. |
| 0.8.7 | Sustained playback | Linux: ten byte-exact live/reference comparisons, 65-second Wind Trap, timed and dynamic stop, HTTP release/cancel. Mac listening pending. |
| SFX Lab 0.2 | Sustained transport | Vanilla/timed, release/cut, bounded WAV capture; Linux HTTP verified, browser/Mac pending. |
| 0.8.8 | Randomization | Linux: four sword-voice sets, varied footsteps and Spark retriggers, fixed-seed PCM parity, 1,153/1,153 default-seed dry routes. Mac Spark, footstep and Link voice checks approved. |
| SFX Lab 0.3 | Seed controls and Scan sort | Random/Fixed, export seed and reversible sort; browser listening pending. |
| 0.8.9 | Gameplay presets | Native cadence for Link, horse and Dodongo; representative held events. Linux: 15 presets, 44 footstep combinations, 1,153/1,153 Vanilla IDs. Mac listening pending. |
| SFX Lab 0.3.1 | Gameplay preview | Preset selector, contextual availability, existing release/export and seed controls. |
| SFX Lab 0.4 | Source Inspector | 1,153 IDs, 1,815 indexed source links, raw auditions, per-source Shared With and subview. Linux tests passed; Mac source navigation and auditions approved. |
| SFX Lab 0.5 | Sequence Inspector | On-demand bounded native trace, runtime operand bytes, ownership and parameter ranges; Linux PCM invariance checked; Mac prototype reviewed (readability remains limited). |
| 0.9 | Dialogue Editor | Mixed SFX by name/ID, 18 specs, echo, native cancellation and raw fallback. Linux HTTP PCM parity passed; Mac Dialogue Editor integrated preview approved. |
| 1.0 | Stable SFX foundation | Representative Linux regression tests and Mac human workflow approved. Full clean cross-platform build matrix not rerun; see release record. |

Track channel, note and envelope events alongside each milestone without changing PCM.

Future investigations include parameter curves, full event timelines, a separate SFX editor/maker,
a possible Gameplay Inspector (Often Played With and gameplay relationships),
live controls in SFX Lab, Music Lab for original compositions,
format differences with MM and a possible Foundation port. These are separate
decisions. A second processor is deferred.
