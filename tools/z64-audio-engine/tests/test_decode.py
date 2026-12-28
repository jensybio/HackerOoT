"""Small known vectors independent of the greeting."""
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from decode import reference, unpad


class Decode(unittest.TestCase):
    book = struct.pack(">II", 2, 1) + bytes(32)

    def test_signed_nibbles(self):
        block = bytes([0xc0]) + bytes([0x87]) * 8
        self.assertEqual(reference(block, self.book), struct.pack(">hh", -32768, 28672) * 8)

    def test_even_padding(self):
        self.assertEqual(unpad(bytes(10)), bytes(9))
        self.assertEqual(unpad(bytes(18)), bytes(18))
        with self.assertRaises(ValueError):
            unpad(bytes(9) + b"X")

    def test_bad_blocks(self):
        for data in (bytes(8), bytes([1]) + bytes(8), bytes([0xd0]) + bytes(8)):
            with self.assertRaises(ValueError):
                reference(data, self.book)


if __name__ == "__main__":
    unittest.main()
