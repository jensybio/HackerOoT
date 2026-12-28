# 2026-12-28 • First native compilation

Source snapshot [7794f43d2](https://github.com/jensybio/HackerOoT/commit/7794f43d2578a4fb4a37f41816906c963e398f5e)
on hero-of-blocks. Tested with GCC 14.2.0 on Linux x86-64 using the original
source and transitive headers retrieved at that revision.

A plain host compile lacked the SDK's C typedefs. Defining _LANGUAGE_C
activates them. Freestanding mode avoids assuming the host libc declarations
match the game's headers. The final probe uses the standalone Makefile.

`make -C tools/z64-audio-engine probe` compiled the unmodified effects.c into
a relocatable object with ten global function definitions. At default flags
`nm -u` reported four unresolved symbols:

- AudioSeq_SequencePlayerDisable
- gAudioCtx
- gBendPitchOneOctaveFrequencies
- gWaveSamples

The separate layout executable produced these byte counts.

| Type | Host | N64 reference |
| --- | ---: | ---: |
| s32 and u32, each | 8 | 4 |
| Pointer | 8 | 4 |
| TunedSample | 16 | 8 |
| AudioCmd | 16 | 8 |
| Acmd | 16 | 8 |
| SequencePlayer | 528 | 352 |
| AudioContext | 44072 | 25680 |

The SDK uses signed and unsigned long for s32 and u32. On this LP64 host,
both double in width. Correcting those aliases alone will still leave wider
pointers. In 0.1 test explicit widths, pointer offsets and command bytes
before connecting the sequence player or RSP.

The effects object was not linked into a player. No ROM build, audio playback,
RSP recompilation, macOS or Windows test was performed.
