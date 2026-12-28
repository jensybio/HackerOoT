"""Mutation tests on private copies of the local NTSC objects."""
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from assets import Object, local, read_effect, reference


class Assets(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.sf = Object(local("soundfonts/Soundfont_0.o").read_bytes())
        cls.bank = Object(local("samplebanks/SampleBank_0.o").read_bytes())
        cls.font, cls.targets = cls.sf.relocate(cls.bank)
        cls.pos = cls.sf.absolute["SF0_SFX_LIST"][0] + 136 * 8

    def test_format(self):
        for data in (self.sf.data[:32], self.sf.data[:-1],
                     self.sf.data[:5] + b"\x01" + self.sf.data[6:]):
            with self.assertRaises(ValueError):
                Object(data)

    def test_relocations(self):
        start = self.sf.sections[self.sf.index[".rel.rodata"]][4]
        for offset, value in ((0, 0xfffffffc), (4, 1), (4, 0xffffff02)):
            data = bytearray(self.sf.data)
            struct.pack_into(">I", data, start + offset, value)
            with self.assertRaises(ValueError):
                Object(data).relocate(self.bank)

    def test_bounds(self):
        header, = struct.unpack_from(">I", self.font, self.pos)
        for offset in (self.pos, header + 4, header + 8, header + 12):
            data = bytearray(self.font)
            struct.pack_into(">I", data, offset, 0xfffffffc)
            with self.assertRaises(ValueError):
                read_effect(data, self.targets, self.bank.payload, self.pos)

    def test_truncated_aifc(self):
        data = local("samples/SampleBank_0/zoraban_girl_hello.aifc").read_bytes()
        with self.assertRaises(ValueError):
            reference(data[:-1])


if __name__ == "__main__":
    unittest.main()
