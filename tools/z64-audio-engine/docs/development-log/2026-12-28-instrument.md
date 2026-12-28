# 0.5.3 · First instrument

0.5.2 Mac listening passed. The project author identified Sample201 as
Link's nightmare in the opening. The purpose of its loop remains unverified.

Linux x86-64, HoB NTSC 1.0. The instrument list contained 91 entries
and one empty slot (49). Sample115 matched the compressed bytes, codebook,
loop points and predictor state. Instrument 52 uses Env1 and decay index 235.
The dominant frequency for its C4 label was about 524 Hz. The C5 render
matched the expected octave waveform. The CLI with VOLUME=0.55 reproduced
take 02 byte for byte.

All 15 takes rendered at 32 kHz stereo. The Env1 tail retained up to two
PCM16 units after the fade. Original integer mixer steps truncate, so the
test permits four units and preserves the actual output. Major and minor
mixes matched the sums of solo renders. Scale, overlap, mixed instrument
and effect timeline, sample zones and previous regression tests passed.
Mac reproduction and ADSR listening remain open.
