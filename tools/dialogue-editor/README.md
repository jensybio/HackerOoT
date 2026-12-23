# Dialogue Editor 0.1

Open `index.html` directly in a browser. The editor runs offline and can be copied
out of this repository as a single file.

The first experiment was to try different emphases in a line of dialogue without
writing C macros or rebuilding the ROM. The four built-in examples are a snapshot
of Zoraban Girl's reception dialogue (0x7600–0x7603) from Hero of Blocks,
`assets/text/message_data.h` at `a08dda7c0`.

## Try it

1. Select “Zoraban” in 0x7601 and click **Rød**. Watch the preview and the
   generated `COLOR(RED)` and `COLOR(DEFAULT)` controls change together.
2. Use Enter for line breaks. Choose a voice cue, or select **Ingen lyd**.
   **Angre** undoes the last edit in the current message.
3. Use **Kopier kode** for one definition, or **Vis alle fire** before copying
   the whole chain. Replace only the matching definitions in your local file.
4. Review with `git --no-pager diff -- assets/text/message_data.h` and check
   the result in game. The sample sound IDs require the corresponding assets.

Edits live in the tab until reload. The editor does not read or write project
files or play audio. Font metrics, colours and width warnings are approximate.

## Ideas

Import existing definitions, load and save a local header with a reviewed diff,
measure lines with the game's glyph widths, and preview timed text and box breaks.
