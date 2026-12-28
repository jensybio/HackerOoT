# Source dependencies

Static inspection of Hero of Blocks NTSC 1.0. The 0.1 tests compile effects.c and data.c.
See [function coverage](function-coverage.md) for what runs. These are candidate boundaries, not a complete link graph.

| Source under src/audio | Retain | Isolation work |
| --- | --- | --- |
| internal/effects.c | ADSR, portamento, vibrato, channel updates | Resolve the four references below and check integer widths. |
| internal/data.c | Pitch tables and waveforms | Check mutable waveform pointers and initialization. |
| internal/playback.c | Note allocation, priority, instrument selection | Requires effects, sequence state, heap and load services. |
| internal/seqplayer.c | Interpreter, channel and layer state | Audit multi-byte reads, writable sequence data, load flags and callbacks. |
| internal/synthesis.c | Tick schedule and command generation | Replace pointer casts with address translation. Preserve sample history. |
| internal/heap.c | Audio specification and buffer sizing | Separate allocation from AI frequency and interrupt operations. |
| internal/load.c | Font relocation semantics and load status | Resolve bank offsets on the host. Investigate bypassing cart DMA with resident samples. |
| internal/thread.c | Command ordering, timing and random state | Replace queues, AI occupancy, task submission and OS counter dependencies. |
| internal/os.c | Hardware behavior as reference | Leave device and cache operations outside the host engine. |
| game/sfx.c | Bank selection, priority and channel IO | Supply centered requests and define stop behavior. |
| game/sequence.c | Command scheduling | Isolate updates from game state. |
| game/general.c | SFX properties and update order | Extract only relevant behavior. Avoid pulling in scene, input and debug UI. |

## First link boundary

The unoptimized GCC object references `AudioSeq_SequencePlayerDisable` from
the sequence player, the shared context `gAudioCtx`, and the tables
`gBendPitchOneOctaveFrequencies` and `gWaveSamples`. Start with a controlled
effects test fixture. Avoid silently stubbing sequence shutdown in production.

The include path starts at `include/ultra64.h`, `include/attributes.h` and
`include/audio.h`. Inspect the generated `build/effects.d` in this tool for
the actual transitive includes on a given compiler. Even this small probe
reaches graphics headers through the SDK umbrella.
