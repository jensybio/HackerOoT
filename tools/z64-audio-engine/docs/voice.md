# Native dry voice

Run test-voice from the README. On macOS, listen from the repo root.

```sh
dir=tools/z64-audio-engine/build/rendered
for take in '' -low -high -half -left -right; do
    echo "HELLO$take"
    afplay "$dir/SF0_EFFECT_ZORABAN_GIRL_HELLO$take.voice.wav"
    sleep 0.5
done
```

Listen for a clean attack and tail, a lower and higher octave, reduced
volume and isolated channels. Compare normal pitch with the 0.4 mono take.
The native mix has a volume ramp and a different level. The last tick
retains its silence.

## Controls

render-voice selects a non-looping order-two ADPCM slot in font 0.
PITCH multiplies tuning. The resulting rate must be at least 0.125 and
below 2. VOLUME is normalized velocity (0 to 1). PAN ranges from 0 (left)
to 127 (right), with 64 near center. The sample limit is 896 KiB minus 64 bytes and the
runner stops after about 12 seconds of rendered audio or a 60-second
wall-clock timeout. Use the trusted local inputs described in asset-inspector.md.

## Execution

The build generates private host copies of playback.c and synthesis.c.
The adapter widens pointer arithmetic and translates SDK address operands
before command packing. Unmapped pointers and non-RAM sample requests fail.
Native sample storage provides a base for offset arithmetic. Actual bytes
live in virtual RDRAM at 0x10000 with zero padding for aligned DMA.
The book starts at 0x7000. ADPCM and resample state occupy 32 bytes each
at 0x8000 and 0x8020. Only those regions and the current stereo output at
0x6000 may change during each task.

Audio_InitNoteSub initializes pitch and target volumes. The original
AudioSynth_DoOneAudioUpdate generates each command list. A fixed NTSC
544-frame schedule submits 176, 184 and 184 frames as separate tasks,
resetting DMEM and reloading the book while retaining both histories.
This models nominal timing. Dynamic AI feedback, sequence control,
headset effects and reverb are excluded. For ADSR, loops and polyphony use
[the timeline runner](timeline.md).
The private packet uses a little-endian host header and big-endian RSP
payloads. Only aspMain output is converted to stereo PCM16 WAV.
