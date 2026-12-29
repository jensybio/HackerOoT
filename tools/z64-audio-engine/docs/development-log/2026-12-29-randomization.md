# 0.8.8 — Randomization (2026-12-29)

The original sequence code reads audioRandom and the native manager uses
AudioThread_NextRandom. The previous host implementation kept audioRandom
constant, collapsing some script choices and repetitive Spark sounds.
A seeded mixer now supplies task-boundary entropy and the manager
incorporates it in its existing recurrence. No game code or assets changed.
This is a deterministic host substitute rather than console clock/AI
buffer replication. Playback and asset discovery restart with the same seed.

Linux checks on local HoB assets:
- 16 seeds per sword voice: 0x6800 (samples 126–129), 0x6801 (132–133),
  0x6820 (168–171), 0x6821 (174–175); all expected variants observed.
- Ground footstep: 11 resampling rates in 16 seeds, sample 20 unchanged.
- Biri, Balinade, Ganon Body Spark: 36 note events, 7 pitch codes,
  10 inter-onset intervals for the default seed and two-second stop.
  Spark 0x0868: 14 notes and 5 intervals. Alternate seed changes PCM.
- Biri with Fever Dream/echo 96 now completes after 7.786 seconds
  including the two-second source period. Full-rate specs 3–6 may end
  after 60 tasks at <=5 PCM counts once the source has finished; existing
  short quiet-floor criterion remains. Reverb DSP is unchanged.
- Fixed-seed output matches reference/finite/live PCM, including after
  asset discovery. Existing sustained and playback suites passed.
- Default-seed dry scan: 947 natural, 201 controlled stops, five proven
  silent; zero blocked. 319 samples, 155 shared. Other seeds are not
  exhaustively scanned.

SFX Lab 0.3 adds Random/Fixed seed (Random default), last seed display,
seed in export filename and Scan ascending/descending/ID sorting.
Random Repeat is a new take, not yet a gameplay-cadence loop.
JavaScript syntax, seed parsing, sorting and HTTP checks are separate
from browser/Mac listening. The latter remains for the user.
Gameplay presets and deeper inspector are deferred.
