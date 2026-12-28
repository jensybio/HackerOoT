# Inspect the built soundfont

From the repository root, run any of the following.

```sh
make -C tools/z64-audio-engine inspect
make -C tools/z64-audio-engine inspect FONT=0 EFFECT=136
make -C tools/z64-audio-engine assets
make -C tools/z64-audio-engine test-assets
```

The first two commands use Python's standard library. The list includes
empty slots. EFFECT selects a zero-based slot in Soundfont 0. Game SFX IDs
need sequence dispatch, planned for later. Other fonts are currently rejected.

The default audio directory is build/ntsc-1.0/assets/audio under the repository.
The inspector reads soundfonts/Soundfont_0.o, soundfonts/Soundfont_0.h
and samplebanks/SampleBank_0.o. Rebuild the game assets after source edits.
The assets target prepares a disposable greeting packet under the tool's build directory.

The test regenerates that packet and checks samples/SampleBank_0/zoraban_girl_hello.aifc
and the project WAV under assets/audio/samples/SampleBank_0. It also needs the
[test-rsp prerequisites](rsp-execution.md). AUDIO_DIR can point to an absolute
directory with the same layout or flat copies of all five files for isolated testing.
Use inputs from the same build. The greeting metadata checks intentionally describe
the current HoB version and may require review after sound edits.
