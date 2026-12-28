# Native foundation

Run `make probe` and `make layout` inside this tool. Both build the same
report. Only the latter uses the native aliases. The test targets use them too.

## SDK types

The project libc shadows host stdint.h. The force-included
`include/platform/native_types.h` temporarily renames the four long-based
SDK aliases when loading ultratypes.h, then uses GCC/Clang exact-width types.
Static assertions check byte width, integer widths and floating-point sizes.
Host pointers retain their full range. This approach assumes the SDK header
still uses those aliases only for the corresponding typedefs. Recheck that
assumption on SDK updates.

## Command boundary

`Acmd` holds RSP words. `AudioCmd` is a different object carrying game audio
parameters, including a possible host pointer. Keep these representations
separate. The tests use the original aClearBuffer macro with DMEM offset
0x340 and length 0x120. Expect words 0x02000340 and 0x00000120.
Z64_WriteCommand emits 02 00 03 40 00 00 01 20 regardless of host byte order.
A second vector exercises all eight byte positions. No bitfield layout,
address translation or RSP execution is inferred from this result.

## Isolating an effect

The Makefile builds effects.c and data.c in separate sections. GNU ld uses
--gc-sections and the Darwin rule uses -dead_strip. The linker can discard
unrelated code without providing fake definitions for shared engine state.
If linking fails, inspect the native objects with nm and check linker support.

Audio_GetPortamentoFreqScale adds speed to the unsigned 16-bit cursor before
reading the high byte. It clamps the lookup position to 127 and clears mode
at the end. The stored cursor keeps its actual value, including overshoot.
For position i the scale is 1 + extent × (table[128 + i] − 1).
For example, position 64 and extent 1 yield 1.418078. Starting at 440 Hz
this gives approximately 623.95 Hz. The tests calculate no audio samples.

The fixtures use fixed expected values from the original table and verify
the cursor and mode. Scale tolerance is 0.000001 for the single-step cases.
The two half steps check exact values at the first two table positions.
These are source-level checks, not a hardware capture.
