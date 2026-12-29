# 0.8.6 — Full SFX compatibility

The Hero of Blocks in-game viewer comparison (0.8.5) passed the user's
representative listening checks on Apple Silicon. Sustained effects such
as Wind Trap still differ in lifecycle: Lab uses a finite preview.
This update addresses catalog coverage only, not sustained playback.

## Three legacy routes

0x3914, 0x3919 and 0x393B share a channel script that falls through
into layer data. The original channel interpreter reads selector 126.
The original reverse lookup uses Fonts_0 + count - selector. In the
reviewed NTSC table that is offset 224 + 2 - 126 = 100, the high byte
of the sequence 50 offset (0x145), giving font 1.

Read the actual local sequence font table object where available or derive
the offsets from the generated assembly. Keep the sequence digest check
and restrict the exception to the exact three IDs, script position,
selector and count. All other unsupported selectors remain guarded.
The actual instrument/sample lookup continues through the native interpreter.
All three routes select SampleBank_0_SAMPLE_0_326_Off and end naturally.

## Five silent routes

0x38FE and 0x6840 through 0x6842 have end-only channel routes. 0x687C
selects font 0 effect 133, a verified NULL tuned sample. No sample is
substituted. Only known routes with clean completion, no observed sources
and zero PCM count as silent success; the NULL route also requires its
trace marker and local slot validation. SFX Lab labels these Silent rather
than reporting a playback failure. A wet-only silent mix with active
sources remains distinct.

## Verification

- Linux x86-64: all 1,153 centered dry previews at default seed/spec:
  947 natural, 201 controlled stops, 5 silent, 0 blocked.
- Compared the previous catalog: the 1,145 previously playable IDs retain
  their status, sources, last audible time and preview length. The previous
  CSV reported stop at a task boundary rather than the current sub-update
  timestamp (3.995 vs 3.98925 seconds); six old/new runner comparisons with
  the same current measurement code were identical, including PCM.
- HTTP integration tests: all eight changed routes in dry and Fever Dream
  full mix, plus the six existing byte-exact stream comparisons, catalog,
  cancellation and validation. JavaScript syntax check passed.
- Assembly fallback was exercised with the local uploaded table; the
  compiled table path and browser listening on Apple Silicon remain to
  be checked. These are isolated centered previews, not a proof of
  all specs, random seeds, or gameplay situations.

No game code or generated audio is committed. Next: sustained playback,
then Dialogue Editor integration.
