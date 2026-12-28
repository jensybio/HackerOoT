# 2026-12-28 • RSP command verification

The 0.2.2 generated runner passed both initial buffer tests on the user's
Apple Silicon machine and on Linux x86-64 using the same supplied translation
and extracts. The Apple build reported two upstream shift-precedence warnings.

For 0.2.3 the Linux run passed all 44 tasks with the generated aspMain.
The second invocation reused the executable and passed again. The synthetic
callback separately detected the deliberate guard violation. All existing
type, command-packing, portamento and generator driver tests passed.
Local extracts, generated C++ and built binaries stay outside version control.

Keep RSPRecomp as the primary backend. The remaining platform check is
the expanded suite on Apple Silicon. See [verification](../rsp-verification.md)
for the reference model and limits. Next, investigate bank offsets and
resident sample loading before attempting audible output.
