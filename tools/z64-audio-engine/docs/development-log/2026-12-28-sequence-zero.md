# 0.6.3 · Sequence 0

The test reads the reviewed 27,440-byte .data section of seq_0.prg.o,
checks its digest and font order, then generates a private header under
build/. A separate runner keeps the existing instrument tests independent
of the sequence object. Each process copies the image into writable memory.
Unknown images are rejected. This is a fixed fixture, not a general loader.

The native interpreter starts 16 channel scripts. The harness writes 1 to
IO 0, 127 to IO 2, 0 to IO 3 and 0x80 to IO 4 on channel 14. The game's
dynamic table selects the handler at 0x6AA4 and layer 0 at 0x6AA8.
Transposition 2 and operand 8 address sound effect 136. Only that effect
is populated. Font 1 has a placeholder for startup channel selection.
The envelope at 0x65F0 is converted to host order. The filter operand
at 0x5FE0 changes from 15 to 0 under script control. Only the identity
filter is supported, with separate RSP history per voice.

## Checks

Linux x86-64 passed idle silence, dispatch, a second trigger in the same
player and a clean process restart. The two starts are 61 tasks apart
(1.037 seconds) so both use the same sub-update phase. The PCM matches
byte for byte at that spacing. The clean restart repeats both PCM and
trace. Step counters start at zero. Inspect channel 14 and layer 0 in
the CSV, then the active voice rows with Q15 rate 12288.

No SFX manager, distance model, room reverb or in-game capture comparison
is included. Keep arbitrary bytecode disabled until operand, stack, jump
and write validation covers other handlers. The current checks rely on
the fixed image, fixed inputs, dispatch budget and subprocess timeout.
