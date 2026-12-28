# Soundfont 0

Read big-endian words explicitly. Derive list lengths from the ELF symbols.
The drum and instrument lists have four-byte pointer slots. The second word
of the font points to the SFX list. Each eight-byte entry contains a sample
header offset and a floating-point tuning value. Both fields are zero for
empty slots 68 and 133 in the tested build.

The sample header contains four words. The first carries the codec in its
top nibble and byte length in its low 24 bits. The other words reference
bank bytes, loop and book respectively. This inspector handles codec 0.
The book has 32-bit order and predictor count followed by 16 bytes per
order per predictor. Follow the relocation even when its name differs
from the sample name. Effect 136 shares SF0_SAMPLE_0_20_BOOK.

Loop records contain start, end, repeat count and a fourth word, followed
by 32 state bytes when looping. Several non-looping entries report an end
one frame beyond complete nine-byte blocks. Preserve the marker without
extending the payload. The greeting has 222 blocks and ends at frame 3552.
