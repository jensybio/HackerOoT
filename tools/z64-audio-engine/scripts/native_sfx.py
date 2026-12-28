"""Build private copies from the same sources as the ROM."""
from pathlib import Path
import sys

src = Path(sys.argv[1])
general = (src / "general.c").read_text()
start = general.rindex("#define DEFINE_SFX", 0, general.index("u8 gIsLargeSfxBank"))
end = general.index("};", general.index("u8 gUsedChannelsPerBank")) + 2
freq = general.index("f32 Audio_ComputeSfxFreqScale(u8 bankId, u8 entryIdx) {")
data = general[start:end] + "\n" + general[freq:general.index("\n}", freq)+2]
Path("build/sfx_data.inc").write_text(data)
Path("build/sfx_manager.inc").write_text((src / "sfx.c").read_text())
