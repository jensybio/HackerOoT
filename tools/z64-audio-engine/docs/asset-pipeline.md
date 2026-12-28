# Audio assets

Use the repository's existing NTSC 1.0 toolchain. The 0.0 probe needs only
headers and source. These later asset steps have been inspected in the root
Makefile but have not been run as part of this milestone.

| Input | Existing operation | Consumer |
| --- | --- | --- |
| Project or extracted WAV | sampleconv produces VADPCM AIFC, with a separate half-rate rule for .half.wav | Sample bank compiler |
| Bank XML and AIFC | sbc generates assembly for the assembler | Sample data |
| Font XML and bank metadata | sfc generates C, header and name files. Target compilation, linking and sfpatch follow. | Instrument and effect definitions |
| Sequence source and generated headers | Preprocess with the OoT MML version and assemble | Sequence bytecode |

Start with outputs from a successful local HoB build under
`build/ntsc-1.0/assets/audio/`. Preserve bank indices, font counts and
sequence-to-font mappings alongside binary payloads. Soundfont objects require
sample-bank symbols to resolve offsets before binary export.

The root Makefile's `AUDIO_BUILD_DEBUG` rules illustrate extracting bank and
font .rodata as .bin and sequence .data as .aseq. They also compare results
against original extracted data. Custom sounds can legitimately differ and
some comparisons can fail the build. Reuse the extraction steps separately.
Do not assume these extra files exist after a default build.

Sequence 0 references both Soundfont_0 and Soundfont_1. The current build
also orders sequence compilation behind generated font headers. Establish
a complete baseline before narrowing dependency tracking. For later incremental
builds, verify that a sample edit refreshes the bank, any affected font offsets
and the preview, without requiring the user to record new audio.
