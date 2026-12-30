# 2026-12-30 — SFX Lab 0.5

Read-only icon rail, source/sequence contexts, bounded analysis endpoint,
runtime operand tracing, per-allocation ownership and observed parameter
ranges. Identical PCM with inspection enabled/disabled in the targeted
native tests (Dead Hand, Spark, Link voice with two seeds, Cursor on
Spec 16 and gameplay footsteps). Dead Hand Bite's layer 0 actually uses
Sample295 and layer 1 Sample266; Spark reuses physical voice slots for
one sequence layer. No ROM-source or asset edits.

Tests: make -C tools/z64-audio-engine test-sequence-inspector;
python3 -B tools/sfx-lab/test_lab.py; node tools/sfx-lab/test_inspector.js.
See sequence-inspector.md for limits and interpretation. Mac visual and
listening checks pending.
