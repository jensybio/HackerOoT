"""Small ELF32 MSB reader for the HoB audio objects."""
import struct

ABS = 0xfff1


def require(condition, message):
    if not condition:
        raise ValueError(message)


def span(data, offset, size):
    require(0 <= offset <= len(data) and 0 <= size <= len(data) - offset,
            f"Range {offset:#x}+{size:#x} outside {len(data):#x} bytes")
    return data[offset:offset + size]


def string(table, pos):
    end = table.find(b'\0', pos)
    require(end >= pos, "Invalid ELF string")
    return table[pos:end].decode("ascii")


class Object:
    def __init__(self, data, payload_section='.rodata'):
        require(span(data, 0, 7) == b'\x7fELF\x01\x02\x01', "Expected big-endian ELF32")
        kind, machine, version, _, _, start, _, size, _, _, stride, count, names = (
            struct.unpack(">HHIIIIIHHHHHH", span(data, 16, 36)))
        require((kind, machine, version, size, stride) == (1, 8, 1, 52, 40),
                "Expected relocatable MIPS object")
        self.sections = list(struct.iter_unpack(">10I", span(data, start, count * stride)))
        self.data = data
        strings = self.section(names, 3)
        self.index = {}
        for i, header in enumerate(self.sections):
            name = string(strings, header[0])
            require(name not in self.index, "Duplicate section " + name)
            self.index[name] = i
        self.ro = self.index[payload_section]
        self.payload = self.section(self.ro, 1)
        table = self.index['.symtab']
        symbols = self.section(table, 2, 16)
        strings = self.section(self.sections[table][6], 3)
        self.symbols = [(string(strings, n), v, length, section)
                        for n, v, length, _, _, section in struct.iter_unpack(">IIIBBH", symbols)]
        self.absolute = {}
        for name, value, length, section in self.symbols:
            if section == ABS and name:
                require(name not in self.absolute, "Duplicate absolute symbol " + name)
                self.absolute[name] = (value, length)

    def section(self, i, kind, stride=0):
        require(0 < i < len(self.sections), "Invalid section index")
        header = self.sections[i]
        require(header[1] == kind and (not stride or
                (header[9] == stride and header[5] % stride == 0)), "Invalid section format")
        return span(self.data, header[4], header[5])

    def relocate(self, bank):
        index = self.index[".rel.rodata"]
        require(self.sections[index][6:8] == (self.index[".symtab"], self.ro),
                "Invalid relocation links")
        output = bytearray(self.payload)
        targets = {}
        for pos, info in struct.iter_unpack(">II", self.section(index, 9, 8)):
            require(info & 255 == 2 and info >> 8 < len(self.symbols), "Invalid R_MIPS_32")
            require(pos % 4 == 0 and pos not in targets, "Invalid relocation site")
            name, value, _, section = self.symbols[info >> 8]
            if section == 0:
                require(name.startswith("SampleBank_0_") and name.endswith("_Off"),
                        "Unsupported external " + name)
                value = bank.absolute[name][0]
                limit = len(bank.payload)
            else:
                require(section in (ABS, self.ro), "Unsupported symbol " + name)
                limit = len(output)
            value += int.from_bytes(span(output, pos, 4), "big")
            require(value < limit, "Relocation outside payload " + name)
            struct.pack_into(">I", output, pos, value)
            targets[pos] = name
        return bytes(output), targets
