# 30 December 2026 – 1.0 consolidation

The project owner accepted Dialogue Editor 0.7 mixed SFX previews and the
representative in-game comparisons. The original objective is complete.
Retain 1.0 as the stable centered SFX foundation in Hero of Blocks.
No new synthesis, UI, gameplay or asset changes.

- Update README and roadmap and record the precise release scope.
- Record the Ares v148 launch recipe: no optional 64DD prompt, 60 ms
  audio buffer and manual native fullscreen; leave exit-fullscreen
  cropping/cursor behavior as a known Ares limitation.
- Preserve future Music Lab, SFX editing and Foundation research as
  separate milestones rather than implying completed support.

## Final regression pass

Linux x86-64, cached native runners and local asset inputs:

- Sequence Inspector: 4 Python tests passed.
- Dialogue Editor: 10 Python tests passed, including native HTTP with
  Z64_TEST_NATIVE=1.
- SFX Lab: 11 Python tests passed, including six byte-identical stream /
  host reference cases, release and validation.
- Both JavaScript regression suites passed (source and sequence inspector
  navigation; Dialogue Editor cue resolution, PCM decoding and fallback).
- Existing source index: 1,153 IDs, 1,815 links; 947 natural, 201 stopped,
  five silent.

The final regression did not rebuild the cached manager objects from
scratch (the workspace lacks the complete game source tree), nor rerun
the Apple Silicon build. Prior Apple Silicon build and listening
feedback is separate evidence. See [release record](../release-1.0.md)
for acceptance and limitations.
