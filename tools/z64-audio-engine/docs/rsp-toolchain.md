# RSPRecomp driver • 0.2.1

Run these optional targets inside tools/z64-audio-engine. Only rsp-recomp is
needed for a normal attempt. It checks inputs before downloading anything.

| Target | Behavior |
| --- | --- |
| make rsp-check | Inspect local extracts offline. No compiler or network required. |
| make rsp-toolchain | Build or locate the tool independently of the extracts. |
| make rsp-recomp | Validate inputs, locate or build the tool, generate and check C++. |
| make test-rsp-config | Run synthetic driver tests in temporary directories without a network. |
| make test | Run the unchanged 0.1 tests. |

## Requirements and pin

The default source is [N64Recomp at 598ce2080](https://github.com/N64Recomp/N64Recomp/tree/598ce2080004a5672d604dceadbda436045307b7).
The driver fetches that commit and its recorded submodules under
`build/dependencies/`. CMake configures Unix Makefiles in Debug mode so
generator assertions remain active. Only target RSPRecomp is requested.
Its direct dependencies include Rabbitizer, fmt and toml++. A first build
needs GitHub access. On macOS with Homebrew, install missing CMake with
`brew install cmake`. Use a C++20-capable toolchain.

Set RSPRECOMP to a trusted executable path to bypass the bootstrap.
The override is reported and its revision is not checked. RSP_INCBIN
overrides the directory containing both files. Use absolute paths when
running make -C. The clean target removes cached tools as well as local
outputs. Do not edit the checkout under build.

## Address assumptions

The default directory is `extracted/ntsc-1.0/incbin/` at the repository root.
The standalone text file starts at byte zero. Its 0xFB0 bytes are mapped
at 0x04001000 (RSP IMEM), not the CPU virtual address from the extraction map.
The pinned generator masks the instruction address to 13 bits and reads
big-endian words. Its generated source includes librecomp/rsp.hpp and
librecomp/rsp_vu_impl.hpp. Supplying those headers is work for 0.2.2.

The [OoT PAL 1.1 configuration](https://github.com/AsadSi/ocarina-of-time-recomp/blob/82f81ce7378ab85184b79c07e2e7dcac732d5026/aspMain.pal-1.1.toml)
suggests 24 big-endian halfwords at data offset 0x10. The driver reads the
actual values from the user's 0x2E0-byte NTSC aspMainData. Each destination
must be word-aligned in [0x1000, 0x1FB0). This is a structural hypothesis.
Valid sizes and targets do not prove a specific ROM revision or correct execution.
Do not substitute PAL or MM jump addresses if the check fails.

## Inspecting a run

A successful run places aspMain.toml and aspMain.cpp in build/generated.
The configuration references the local extracted text. The log captures
the generator's output in recomp.log. All three are local and cleared at
the start of the next generation attempt. The driver rejects unhandled
diagnostics, partial output, unsupported exits and missing branch labels.
There is no instruction skip list. The result still requires compilation,
a runtime and a guarded execution test. If reporting a failure share the
diagnostic text, keeping extracts and generated source local.
