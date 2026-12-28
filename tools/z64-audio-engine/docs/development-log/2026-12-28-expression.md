# 0.5.4 · Expression and modulation

The 0.5.3 instrument listening checklist passed on Mac. Linux x86-64
verification for 0.5.4 included both pitch tables, octave PCM equality
with direct C5, 80-tick vibrato delay and 32-tick periodicity, ramps,
both glide directions, upper-zone selection and per-voice isolation.
The combined demo matched byte for byte with tracing enabled and disabled.
Standalone render-timeline reproduced the test WAV and CSV. Prior native,
RSP, asset, decode (including sampleconv), voice, timeline and instrument
tests passed. Mac execution and listening remain open.

Demo SHA256 of big-endian stereo PCM without WAV header

`620d4c7acb342bc3c44d514b409c23de429d571c13fcb56588d5e7473d276807`
