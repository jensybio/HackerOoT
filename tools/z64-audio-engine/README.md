# Z64 Audio Engine 0.0

A host-side audio research project for Hero of Blocks. The first playback goal is to
hear Zoraban Girl's greeting through the same sequence and synthesis logic used by
the game. This release measures portability. It does not play audio yet.

## Run the probe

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
of commits. The ROM build and Dialogue Editor remain independent of this tool.
