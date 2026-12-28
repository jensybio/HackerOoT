# 2026-12-28 • RSP execution harness

The user's 0.2.1 Apple Silicon run built RSPRecomp at 598ce2080 and
generated a 79,730-byte aspMain.cpp. The 24 local NTSC targets matched
the PAL reference. This establishes generation, not execution or identical
microcode across versions.

For 0.2.2 we moved the test from DMEM 0x320 to 0x580, the scratch region
identified in synthesis.c. See [the task layout](../rsp-execution.md).
The Linux x86-64 run used pinned upstream files staged through the GitHub
connector. GCC compiled the actual runtime and vector headers. A synthetic
callback verified the command bytes and passed both buffer cases. The
negative control caught an intentional write at physical 0x5FFC.
The native effects suite and five generator driver tests also passed.

The workspace has no local game extracts or generated aspMain.cpp.
The real target stopped at input discovery. Automatic runtime checkout,
the Apple Silicon build and both real microcode runs need local verification.
Do not mark 0.2.2 complete on fixture results alone.
