# 2026-12-30 — 0.9 Dialogue Editor integration

Dialogue Editor 0.7 uses the shared native live PCM playback API without
running SFX Lab or its source scan. The existing message format, source
patching, save endpoint and raw WAV lookup are unchanged. The loopback
audio bridge validates the canonical SFX ID, seed, spec and room echo,
streams bounded batches and cancels a replaced, stopped or disconnected
preview. No new audio assets or WAV library are generated.

Linux integration tests verified 1,153 addressable IDs and bit-identical
PCM against the same engine for the custom greeting, Dead Hand Bite,
Link voice (Spec 16) and Cursor. Wind Trap sustained playback and
cancellation passed. Unit tests cover raw-only fallback, origin/request
validation, save-route isolation and name/hex resolution. Mac clean
build, browser layout and listening remain human verification tasks.
