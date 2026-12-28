# First sound

Use the current built bank, font, generated header and AIFC files from the same
HoB checkout. Other slots also use the generated SampleBank_0.xml to identify
the AIFC filename. The compressed input and coefficients come from the objects.
AIFC supplies the rate and frame count and verifies both inputs. One trailing
zero byte is allowed for even alignment after an odd number of ADPCM blocks.

The renderer supports Soundfont 0, non-looping ADP9, order two and up to eight
predictors. Each block contains a scale and predictor byte plus 16 signed
four-bit residuals. The independent Python decoder calculates two groups of
eight samples using Q11 coefficients and signed 16-bit saturation.

For each task the runner clears DMEM, loads the coefficient table, stages up
to 32 blocks at 0x580 and decodes at 0x800. A_INIT starts the first task.
A_CONTINUE restores 32 bytes of history from RDRAM at 0x7200. Skip the
history prefix in DMEM when saving. Compare the entire memory image with
expected output and state after each task. Only bytes read from the RSP
output region go into the rendered WAV. The reference WAV uses Python PCM.

Run test-decode for batches of 1, 7, 32 and 32 blocks. The last run tests
repeatability. The test also checks the other non-looping Zoraban Girl
samples directly from bank data. If tools/audio/sampleconv/sampleconv exists,
the greeting must also match its pcm16 conversion without --matching.
Set SAMPLECONV to an absolute executable path to override it.

## Listen on macOS

From the repository root after test-decode, run each command separately.

```sh
afplay assets/audio/samples/SampleBank_0/zoraban_girl_hello.wav
afplay tools/z64-audio-engine/build/rendered/SF0_EFFECT_ZORABAN_GIRL_HELLO.reference.wav
afplay tools/z64-audio-engine/build/rendered/SF0_EFFECT_ZORABAN_GIRL_HELLO.wav
```

Compare attack, tail, pitch and any clicks at equal volume. The original WAV
precedes lossy compression. The two decoded files should sound identical.
This is isolated source-rate playback. Sequence timing, pitch changes,
resampling, envelopes, reverb and the game mix remain separate milestones.
