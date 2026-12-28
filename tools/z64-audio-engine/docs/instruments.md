# First instrument

Use the README commands. The inspector reads the relocated instrument
pointer list, range limits, sample headers, tuning, decay index and signed
envelope points from Soundfont_0.o. INSTRUMENT=all lists slots. An empty
slot or unsupported codec cannot be played. Codec 3 is small ADPCM.
The test requires the built samples/SampleBank_0/Sample115.aifc under
the same audio directory as test-assets.

NOTE uses OoT pitch labels. C4 selects index 39 (unity in gPitchFrequencies).
For instrument 52 this sounds around 524 Hz. Try C3 for roughly 262 Hz.
Use flats such as Eb4 or quote sharp names in the shell. Zone selection
uses the note index before PITCH, with inclusive normal limits. The native
renderer multiplies sample tuning and PITCH by the original pitch table
entry. The resulting ratio must be in [0.125, 2). PAN and VOLUME follow
render-voice. DURATION in seconds limits output to at most 12 seconds.
The renderer writes build/rendered/instruments/SF0_INST_NUMBER-NOTE.wav.
Repeat renders replace this file. A duration cut can interrupt a held tone.

## Listening

From the repository root on macOS, use moderate volume.

```sh
for f in tools/z64-audio-engine/build/rendered/instruments/[0-9]*.wav; do
    echo "${f##*/}"
    afplay "$f"
    sleep 0.6
done
```

| Takes | Listen for |
| --- | --- |
| 01–02 | Flat loop versus the natural rise and fade of Env1 |
| 03–04 | Fast and slow attack reaching the same level |
| 05–06 | Different times to reach the same lower level |
| 07–08 | Different held levels after the same decay time |
| 09–10 | Rapid release versus slower decay requested at the same tick |
| 11 | Octave above take 03 |
| 12–13 | C major and minor triads |
| 14–15 | Overlapping tails and an ascending scale |

## Timeline controls

Use instrument and note instead of effect. Original envelope, available
loop and decay stop are defaults for instrument events. Explicit loop=false
plays through to the sample end marker once. Set stop to hear a tail before
the timeline ends. Optional decayIndex (1–255) selects the original decay
curve when stopMode is decay. Release is the fixed fast stop. The sustain
pairs use a held envelope target, independent of channel sustain handling.

ENVELOPE or the JSON envelope field accepts original, flat, default, attack,
steady, slow-attack, fast-decay, slow-decay, low-sustain and high-sustain.
The original path copies up to eight signed delay/target pairs per voice.
Only ramps, hold and disable are supported. The adapter rejects other control
instructions. These are dry instrument tests without sequence 0 dispatch
or game reverb. Timelines can add [pitch expression](expression.md).
