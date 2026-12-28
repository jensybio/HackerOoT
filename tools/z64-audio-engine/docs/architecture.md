# Architecture proposal

The first consumer is Dialogue Editor. Keep its browser, Python server and
audio device outside the engine. A future inspection tool should be able to
advance the same engine without opening an audio device.

## One render request

1. A host submits an SFX ID. For dialogue, use the centered request semantics
   in `src/code/z_message.c` and `include/sfx.h`.
2. Game audio chooses a channel and sets properties and IO ports. The sequence
   player executes a writable instance of Sequence 0. Preserve an untouched
   source image so resetting a session can undo sequence writes.
3. Playback assigns notes and effects update envelopes, pitch and vibrato.
   `AudioSynth_Update` in `src/audio/internal/synthesis.c` already advances
   sequences. Calling the interpreter separately here would advance time twice.
4. Synthesis emits commands for the Reality Signal Processor (RSP). One backend
   executes the commands into a stereo PCM buffer. Keep its C++ details behind
   a C boundary.
5. The host drains the buffer. Keep any surplus frames for the next request.
   Different host request sizes must preserve the engine's internal tick cadence.

## Memory boundaries

| Representation | Rule |
| --- | --- |
| Asset bytes | Decode big-endian integers and validate offsets against bank sizes before use. |
| Host state | Use explicit widths for arithmetic and full-width pointers for host objects. |
| RSP memory | Translate addresses to offsets in a bounded memory region. Check command packing and alignment separately. |

The probe found that even the two-word RSP command doubles in size on the test
host. Keep the serialized command format independent of the host struct.
An N64 data file cannot safely be cast to the measured host structures.

## Scope

Start with resident samples and a synchronous pull loop. Preserve the option of
logging note events later. No public API, real-time threading contract, second
processor, music editor or MM compatibility is promised by this release.
