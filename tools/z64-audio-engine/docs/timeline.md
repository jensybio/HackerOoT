# Test timelines

Start with [voice-demo.json](../tests/timelines/voice-demo.json). FILE is
relative to the tool directory unless absolute. The renderer replaces
build/rendered/timeline/NAME.wav for an input named NAME.json. This format
drives synthesis tests directly. It bypasses sequence 0 and SFX dispatch.

A document has duration in seconds (up to 12) and a voices array of 1–256
events. Eight slots can play simultaneously. Each event accepts these keys.

| Key | Meaning | Default |
| --- | --- | --- |
| effect | Font 0 slot with standard ADPCM | required |
| start | Start time in seconds | 0 |
| stop | Time to request a fade, before the timeline ends | natural end |
| stopMode | release or decay | release |
| envelope | default, attack or flat | default |
| loop | Enable the sample's infinite loop | false |
| pitch | Multiplier, effective rate in [0.125, 2) | 1 |
| volume | Normalized velocity 0–1 | 1 |
| pan | Integer 0–127, left to right | 64 |

Events round up to a 176/184/184-frame synthesis boundary. The log shows
actual event times. Duration cuts the final mix to the nearest output frame,
so allow space for fades. Equal starts keep file order. Each start takes
the first free slot. Fading voices keep their slots until disabled. A ninth
concurrent start fails without stealing another voice.

Flat preserves the 0.5.1 path and disallows stop. Default uses gDefaultEnvelope.
Attack uses a 60-unit ramp then hold. Original Audio_AdsrInit and
Audio_AdsrUpdate run with the three-tick NTSC scaling while synthesis sees
one snapshot per task. Stop requests take effect after the current ADSR step.
Release uses 1/3 per step. Decay uses channel index 240 and zero sustain.
The host supplies these actions directly. Sequence priorities come later.

Each slot owns a private compressed copy at 0x10000 + slot * 0xE0000,
coefficients at 0x7000 + slot * 256, histories at 0x8000 + slot * 64
and loop predictor state at 0x9000 + slot * 32. Only active histories and
the current PCM window may change. The loop test additionally captures
256 bytes at 0xA000 before resampling. All slots share one command list.
Loop regions shorter than 512 source frames are outside this test adapter.

## Listening on macOS

From the repository root after test-timeline, use headphones at modest volume.

```sh
dir=tools/z64-audio-engine/build/rendered/timeline
for take in hello-original hello-adsr sigh-attack giggle-release giggle-decay sample201-loop sample201-stop duet stereo-dialogue voice-reuse voice-demo; do
    echo "$take"
    afplay "$dir/$take.wav"
    sleep 0.5
done
```

Compare the two giggle tails. Listen at 2.357, 3.870 and 5.384 seconds in
sample201-loop. Check stereo separation and whether the second greeting
in voice-reuse sounds like the first.

Instrument events use [instrument and note](instruments.md) in place of
effect. Both types can play in one timeline. See [ocarina.json](../tests/timelines/ocarina.json).

Each event can also carry [expression](expression.md). Pass TRACE=1 to
render-timeline to write a CSV next to the WAV. Trace output is only
refreshed when requested.
