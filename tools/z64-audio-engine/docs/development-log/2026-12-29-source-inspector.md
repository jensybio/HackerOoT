# SFX Lab 0.4 — Source Inspector (2026-12-29)

Implemented the intrinsic sample/sequence-source graph, with direct
raw AIFC/waveform audition, source-specific Shared With, direct SFX
play and a single related-ID subview with Back. Navigation and inline
playback are independent from Library selection. No gameplay
relationships or sequence instruction editor yet.

Source index: fresh 1,153-ID dry scan, 32 reviewed variant/context
routes, 54 additional links (1,815 links total). The original dry
scan remains 947 natural, 201 controlled stops, five silent, zero
blocked. No game code or assets changed. See source-inspector.md
for scope and image pinning.

Linux verification: native variant tests, raw three uploaded AIFCs
and ADP5 container fixture, all eight native waveform tables, ten
HTTP tests and Node Inspector state tests passed. Actual browser
test could not start because this environment lacks a Chromium
binary; Mac listening and UX verification are pending.
