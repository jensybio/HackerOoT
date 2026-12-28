# RSP command verification

Run `make -C tools/z64-audio-engine test-rsp` from the checkout root.
The original two guarded tasks run first. The generated microcode then runs
14 command lists three times. Only the first pass prints each case. The
second starts without an explicit DMEM reset. The third clears DMEM first.
The runtime still reloads task data on each call. Every result must match
the same independently constructed bytes.

## Memory checks

The extended suite loads 1024 bytes at DMEM 0x580. The two mono blocks start
at 0x600 and 0x700. The separate output region starts at 0x800. Save the
whole window, including untouched bytes, then compare the entire RDRAM
backing store. This checks persistent changes within the window and in RAM.
It cannot see transient writes or changes elsewhere in DMEM.

| Operation | Cases | Expected result |
| --- | ---: | --- |
| DMEMMove | 2 | Copy 32 or 192 bytes to a disjoint region. Preserve the source. |
| Duplicate | 2 | Copy the same 128-byte source block once or three times. |
| Interleave | 1 | Alternate left and right signed 16-bit samples for 64 frames. |
| AddMixer | 1 | Add to the right channel and clamp to signed 16-bit range. |
| Mix | 7 | Scale the left channel into the right at seven signed gains. |
| Mix then Interleave | 1 | Preserve left and interleave it with the updated right. |

The SDK macros in rsp/task.c build the command list. The scalar reference
in rsp/reference.hpp uses no RSP implementation functions. Its inputs
cover both extrema, positive and negative overflow, cancellation, odd
values near zero and different amplitudes across the block.

## Fixed-point mixer

For the tested NTSC microcode the destination coefficient is 32767.
VMULF supplies the rounding bias and VMACF accumulates the source term.
For signed PCM values L and R, compute the following in wide arithmetic:

    total = R * 32767 + L * gain + 16384
    expected = clamp(floor(total / 32768), -32768, 32767)

Gain values are 0, 8192, 16384, 24576, 32767, -16384 and -32768.
At zero gain an existing R of 32767 becomes 32766. At half gain and
R = 0, L = 1 gives 1 while L = -1 gives 0. Integer truncation toward
zero would give the wrong answer for some negative totals.

Matching these buffers verifies the listed cases against the reference.
No physical-console comparison, sample decoding, resampling or playback
is implied.

## Incremental builds

The generated runner and synthetic harness have separate input signatures.
Changes to the selected source, task object, runner, reference, pinned RSP
headers, driver, compilation flags or compiler version trigger a rebuild.
Remove build/rsp_task.inputs to force relinking without deleting dependencies.
Third-party includes use system search paths. The original Clang shift
diagnostics concern reciprocal and inverse-square-root calculations. Their
arithmetic is outside this test suite. No upstream files were modified.
