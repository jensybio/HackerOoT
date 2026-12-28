# Roadmap

Each row names the evidence needed to close the milestone. 0.1 passed on Linux x86-64 and
Apple Silicon. Keep changes local to this tool while exploring the port.

| Version | Milestone | Exit test |
| --- | --- | --- |
| 0.0 | Research and project foundation | Compile effects.c separately, inventory missing symbols and measure host sizes. |
| 0.1 | Native foundation | Verify widths and serialized layouts, then run one isolated effects calculation against a reference. |
| 0.2.1 | RSP recompilation | Generate and inspect aspMain.cpp from local NTSC extracts. Passed on Apple Silicon. |
| 0.2.2 | First RSP execution | Isolate runtime and memory. Generated tasks passed on Linux and Apple Silicon. |
| 0.2.3 | Command verification and stabilization | Eight commands and 44 tasks passed on Linux and Apple Silicon. |
| 0.3 | Memory and assets | Inspect font 0, reject invalid offsets and transfer greeting through aspMain. Passed on Linux, Apple Silicon pending. |
| 0.4 | First sound | Decode a local sample through the processor and verify PCM length and content. |
| 0.5 | Sequence engine | Trigger a note using the interpreter and verify timing across buffer boundaries. |
| 0.6 | SFX engine | Play 0x6880 by ID and test shared dispatch, layered sounds and stopping loops. |
| 0.7 | Authenticity | Compare centered playback with controlled game references and record deviations. |
| 0.8 | Dialogue Editor | Preview by ID while preserving the existing raw sample fallback. |
| 0.9 | Instrumentation | Inspect channel, note and envelope events without changing PCM. |
| 1.0 | Stable engine | Reproduce documented builds and tests on Apple Silicon and Linux x86-64. |

Future investigations include SFX Lab, Music Lab for original compositions,
format differences with MM and a possible Foundation port. These are separate
decisions. A second processor is deferred.
