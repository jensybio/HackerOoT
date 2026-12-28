# Pitch expression and Performance Trace

Use [expression.json](../tests/timelines/expression.json) as a starting point.
The timeline supplies synthetic channel controls to the original note
functions. It does not interpret sequence bytecode. Each voice has its
own channel, layer, vibrato phase and portamento state.

## Listening on macOS

Run test-expression first. From the repository root at moderate volume

```sh
for f in tools/z64-audio-engine/build/rendered/expression/*.wav; do
    echo "${f##*/}"
    afplay "$f"
    sleep 0.6
done
```

| Take | Listen for |
| --- | --- |
| 01 | Steady ocarina |
| 02 | Bend up, down and back to center |
| 03 | Constant full octave bend, compare with 01 |
| 04 | Vibrato after 80 synthesis ticks (about 0.45 seconds) |
| 05 | Changing speed and depth, returning to a steady note |
| 06–07 | Continuous upward and downward octave slides |
| 08 | Expressive upper voice against a steady lower voice |

## Event fields

Add an optional expression object to a voice. All fields are optional.

| Field | Meaning |
| --- | --- |
| bendRange | 2 (default) or 12 semitones, selecting one of the game's bend tables |
| vibratoDelay | 0–255 units of 16 ticks before vibrato starts |
| glide | Instrument only. Supply to as a note label and time as an integer 1–255 |
| controls | Up to 16 points including the implicit initial point |

Each control point requires at in absolute timeline seconds. Times round
up to ticks and must strictly increase after rounding. Missing values
retain the previous target. If the first point is later than the voice
start, the renderer inserts neutral settings at the start.

| Point field | Meaning |
| --- | --- |
| bend | Signed integer −128..127, initially 0. Linear interpolation of signed indices between points, then original table lookup |
| depth | Vibrato target 0–255, initially 0. Multiplied by 8 |
| rate | Vibrato target 0–255, initially 64. Multiplied by 32 |
| ramp | Duration of new depth/rate changes in units of 16 ticks. Default 0, only after voice start |

Bend interpolation belongs to the timeline. Add equal points for a hold.
Vibrato uses Audio_NoteVibratoInit and Audio_NoteVibratoUpdate, including
the original sine table and delayed depth/rate updates. Each control point
can retarget an ongoing ramp. A voice with no active depth retains phase.

Glide uses non-tempo mode 2. Both endpoints use the sample for the higher
pitch index. Speed is floor(131072 / (3 × time)), capped at 32767.
Audio_GetPortamentoFreqScale advances the original curve once per tick.
The final effective rate must stay in [0.125, 2). Out-of-range combinations
abort the render. Tempo-dependent slides, sequence-driven events and
multi-note legato remain for the sequence engine.

## Reading the CSV

Rows are sampled before synthesis on each active tick. Join event (zero-based
input array index) to the timeline, even when the allocator reuses slot.
Seconds and frame refer to the tick start. Sample is the bank symbol and
aifc is the source filename if SampleBank_0.xml is present. For example
SAMPLE_0_115 maps to Sample115.aifc. The instrument, note or effect
columns identify the trigger. Plot bend, vibrato and glide against seconds.
Their product times base_rate gives the requested source/output ratio.
pitch_q15 is the packed resampling rate after quantization. Divide by 32768
for the applied ratio. Velocity includes ADSR. Target left/right are mixer
targets before ramping. These columns describe controls, not measured Hz
or output amplitudes.
