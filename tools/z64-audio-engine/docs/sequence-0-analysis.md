# Sequence 0 and the first dialogue fixture

Baseline: Hero of Blocks commit `7794f43d2578a4fb4a37f41816906c963e398f5e`.
Follow [Sequence 0](../../../assets/audio/sequences/seq_0.prg.seq) and the
[voice table](../../../include/tables/sfx/voicebank_table.h).

## Zoraban Girl greeting

1. Message SFX uses a centered request. ID `0x6880` maps to
   `NA_SE_VO_ZORABAN_GIRL_HELLO`. The bank is 6 and the low index is 0x80.
2. The SFX manager selects an available voice channel. Sequence 0 installs
   voice handlers on channels 14 and 15. IO port 0 triggers playback and port
   4 supplies the low index. Large banks also use port 5 for the high bit.
3. `CHAN_ZORABAN_GIRL_HELLO` starts `LAYER_ZORABAN_GIRL_HELLO` on layer 0.
   The SFX instrument uses transpose 2 to address the effect range starting
   at 128. The note operand subtracts 128 and velocity is 100.
4. Soundfont_0 resolves `EFFECT_ZORABAN_GIRL_HELLO` to
   `SAMPLE_ZORABAN_GIRL_HELLO`. SampleBank_0 points to `zoraban_girl_hello.aifc`.

## Static survey

The earlier NTSC 1.0 survey selected active conditional branches, counted
DEFINE_SFX rows in seven bank tables and excluded names containing DUMMY.
It inspected each start section and directly named layers without executing
jumps, subroutines, dynamic tables or sequence writes.

| Measure | All banks | Voice |
| --- | ---: | ---: |
| Rows including dummy names | 1270 | 139 |
| Remaining IDs | 1153 | 125 |
| Distinct start channels among remaining IDs | 958 | 74 |
| Multiple direct layer loads | 473 | 0 |
| Directly observed portamento | 507 | 1 |
| Selected dynamic operations (rand, stseq, stptr, ldptr or ldio prefixes) | 156 | 93 |
| No layer load in the start section | 64 | 48 |

Categories overlap. Counts describe source structure, not playable coverage.
Across the sequence the survey counted 1555 layer loads, 580 portamento
instructions, 391 envelope selections and 85 stseq writes. One shared routine,
CHAN_6520, serves 39 voice IDs. It derives note parameters from the ID and
patches sequence bytes. A first-sample lookup misses that behavior.

After the greeting, test a shared voice dispatcher, random variants, a pitch
glide and a looping multi-layer effect. Reset mutable sequence state between
isolated runs and also test repeated triggers without a reset.
