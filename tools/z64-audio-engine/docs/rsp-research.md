# Audio processor decision

Investigate **RSPRecomp first**. Implement one backend. The fallback stays on
paper until the first experiment shows a concrete obstacle.

## Primary experiment

The NTSC 1.0 extraction map in `baseroms/ntsc-1.0/config.yml` identifies
`aspMainText` (0xFB0 bytes) and `aspMainData` (0x2E0 bytes).
`data/rsp.rodata.s` includes both and `src/audio/internal/thread.c` binds them
to an audio task. The map gives CPU virtual addresses. Determine the RSP entry
point and instruction memory placement independently.

1. Check local extract sizes and establish the task memory layout.
2. Try generating C++ locally with [RSPRecomp](https://github.com/N64Recomp/N64Recomp/tree/main/RSPRecomp).
   Record unsupported instructions, jump targets, overlay requirements and
   the smallest set of runtime headers needed.
3. Submit a bounded load, clear and save test with sentinel bytes on each side.
   Check the output and guards before attempting sample decoding.
4. Verify the same task on Apple Silicon and Linux x86-64. Record byte order,
   build flags and the exact tool revision.

[Zelda64Recomp](https://github.com/Zelda64Recomp/Zelda64Recomp/blob/dev/CMakeLists.txt)
builds an aspMain translation. This is precedent, not a compatibility test for HoB.

## Fallback evidence

Compare [Mupen64Plus 2.6.0](https://sources.debian.org/src/mupen64plus-rsp-hle/2.6.0-2/src/alist_nead.c/)
function `alist_process_nead_oot` with `include/ultra64/abi.h` and synthesis.c.
Twenty of 23 compared commands have named counterparts. Dispatch alone cannot
verify sample accuracy. Log actual opcodes before deciding which gaps matter.

| Opcode | Trigger in synthesis.c | HLE concern |
| --- | --- | --- |
| 0x03 | bookOffset 2 | Unknown handler |
| 0x19 | bookOffset 3 | Outside the 0x18-entry table |
| 0x17 | CODEC_S8 | Unknown handler |

Sequence 0 has no explicit `samplebook` mnemonic in the inspected source.
Small ADPCM uses opcode 1 with flag 4, distinct from S8. Test both ADPCM modes.
Consider custom DSP only for measured gaps.

## Distribution review

[N64Recomp](https://github.com/N64Recomp/N64Recomp) lists MIT,
[N64ModernRuntime](https://github.com/N64Recomp/N64ModernRuntime) lists GPL-3.0
and the linked HLE source specifies GPL-2.0-or-later. Review exact dependencies,
generated code and redistribution terms before integration. No backend code or
extracted assets ship in this milestone.
