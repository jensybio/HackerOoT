# Source Inspector (SFX Lab 0.4)

This is the intrinsic source graph for SFX IDs, not a gameplay event graph
or a complete symbolic interpreter of the sequence language.

## Local index

The first launch scans all 1,153 named IDs with the existing default-seed
12-second bounded dry probe and its controlled release fallback. The
source index unions those observed sources with reviewed selector tables
for 30 voice IDs and two context-dependent ocarina IDs. The original
Sequence 0 image is already pinned; labels are resolved in the actual
ELF object, not interpreted as vanilla addresses. E.g. ARRAY_616D has
moved in HoB and contains the four effect indices for Sword N.

Voice table entries include random alternatives and channel-state
alternation (Hang and Auto Jump). Navi Call retains the simultaneously
observed instrument layer along with the three selectable voice samples.
Ocarina/HINT_MOVIE include six instrument sources selected via IO7;
not all of these are heard in an isolated default preview. Random
pitch/duration in nonvoice routes must not be interpreted as a different
sample unless the resolved sample actually changes.

The resulting 1,815 source links (1,761 observed links + 54 reviewed
additional links over 32 IDs) cover 353 distinct sample/wave names. The
five intentionally silent IDs have no sources. The index is not an
exhaustive proof over arbitrary gameplay states, environments or program
modifications. The catalog labels the evidence and marks blocked scans
partial. A new ordinary playback can add an observed source in the
browser session, never shrink the existing list. Gameplay presets can
submit separate IDs (e.g. Adult Link and gear layers); these observations
must never be merged into the intrinsic graph.

Cache: `build/coverage/source-index.json` is ignored, fingerprinted over
the native diagnostic runner, microcode, Sequence 0, fonts, samplebank,
catalog headers and indexing code. Stale or missing cache triggers the
scan. Delete the file to rescan. The index also refreshes the existing
dry coverage report. Neither raw audio nor generated game data is
committed.

## Raw audition

Each sample name resolves to a bank relocation and a trusted local
SampleBank_0.xml entry. The parser reads the original AIFC COMM sample
rate and frame count, compares its ADPCM bytes and book to the built
bank, and decodes the entire source once. Both ADP9 and ADP5 are
supported by the existing scalar decoder, which was independently
tested against the RSP. Loop endpoints are not the raw file length.
The actual source's mono PCM is duplicated to stereo for the shared
transport; WAV export retains its native rate and unscaled dual-mono
PCM. Raw playback ignores acoustic settings, sequence instructions,
and loop metadata. Missing files disable the individual play button;
mismatching local AIFC data is rejected instead of playing stale data.
Synthetic waves use the existing native waveform demo at 250 Hz (not
a recreation of a particular mixed SFX's pitch).

The loopback service accepts an exact known source key, not a filename
or path. No new PCM files or pre-rendered library are required. SFX
auditions use the existing native engine and active spec/echo/mix/seed
in Vanilla mode, independently from Library's Gameplay/Timed setting.
They do not force a particular sample from the selected relationship.
One transport at a time; inline preview never changes Library selection
or filters. Back restores the main selected source, and subviews do not
provide recursive Shared With navigation.

## Verification

- Source index regenerated from local audio objects: 947 natural,
  201 controlled stops, five silent, zero blocked.
- Exact voice source sets, four native multi-seed comparisons,
  alternation, contextual instrument selection and empty routes.
- Three actual AIFC source files at 12, 20 and 32 kHz; ADP5 bank-derived
  container fixture at 16 kHz; all eight waveform auditions.
- Ten HTTP integration tests including raw PCM and invalid source keys.
- Node state/DOM smoke tests for navigation, source-specific reverse
  lookup, inline targets, non-shrinking index and no gameplay pollution.
- Full browser layout/audio listening remains for the Mac test.
