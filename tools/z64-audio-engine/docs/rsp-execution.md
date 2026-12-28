# First RSP task

Run `make test-rsp` inside this tool. Requires the 0.2.1 toolchain and local
NTSC 1.0 extracts, plus a little-endian C++20 host (ARM64 or x86-64 with
SSE4.1). RSP_INCBIN still overrides the input directory. No regenerated
ROM or graphics subsystem is involved.

## Isolation

The [runtime pin](https://github.com/N64Recomp/N64ModernRuntime/tree/e4342ae030a9d94aa97a81aafd3368ed7daa74df)
references the same N64Recomp revision used for translation. Only
librecomp/src/rsp.cpp and the necessary headers are compiled alongside the
local aspMain and the runner. ARM64 uses the runtime's bundled sse2neon.
The C command builder uses the game's SDK. The C++ task runner uses the
runtime's 64-byte OSTask and 32-bit physical offsets. The two sides share
only task constants and a byte buffer. Upstream code stays local under
build/dependencies. Review upstream licenses before distributing binaries.

The driver checks the extract sizes and jump table. It regenerates on a
missing source, missing or different TOML, or newer text extract. Force
regeneration with make rsp-recomp if files were replaced preserving mtimes.
The driver caches each runner by build inputs and compiler version. After changing compilers, remove
build/task.o before retrying. A full clean also deletes dependency caches.

## Initial two tasks

- Stage text at RDRAM 0x1000 and data at 0x2000, with zero padding.
- Store three 8-byte commands at 0x4000. Convert big-endian byte streams
  to the runtime's word-swapped view once, including microcode data.
- The runtime initializes reciprocal tables, copies the task to DMEM 0xFC0,
  transfers initial data and calls the selected microcode. Require Broke.
- Load 352 bytes from RDRAM 0x5000 to DMEM 0x580. This is the game's
  DMEM_UNCOMPRESSED_NOTE scratch area. Clear 288 bytes starting at 0x5A0.
  Save the entire block to RDRAM 0x6000.
- Compare every final RDRAM byte with an independent expectation, including
  the two 32-byte edges, original input, command list and unused memory.
  Repeat with a varying nonzero pattern after resetting memory.

The backing allocation covers the runtime's 24-bit DMA address range plus
one DMEM transfer. The unused upper half guards the nominal 8 MiB region.
Runtime assertions stay on. The comparison detects persistent changes,
not transient writes or reads. This is a diagnostic runner, not a sandbox.

## What counts as a pass

The final verification message covers these tasks and the [extended suite](rsp-verification.md).
A numeric exit diagnostic of 1 means Broke in the pinned runtime, which is
a normal microcode stop. A process timeout, signal, unexpected exit or byte
mismatch fails the target. For a byte mismatch report the first physical
address, expected byte and observed byte. Keep generated files local.

Use `make test-rsp-harness` without game assets to test the bridge with a
synthetic callback. It checks all six command words, task placement, byte
order, DMA and deliberate corruption. It uses the same pinned runtime but
never links the generated function. Neither test produces audible output.
