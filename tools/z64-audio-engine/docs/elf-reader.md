# ELF reader

The two inputs are relocatable big-endian ELF32 MIPS objects. Locate .rodata
and .symtab through the section name table. Follow the symbol table link
to its string table. Keep symbol indices intact, including unnamed entries.

For each .rel.rodata entry, check its target section and symbol table.
R_MIPS_32 adds the existing big-endian word at the relocation site to the
symbol value. Absolute font symbols already denote local offsets. Resolve
undefined SampleBank_0_*_Off symbols against the bank's absolute definitions.
Keep bank and font address spaces separate. The result is a private copy.

Reject unknown relocation types, bad indices, duplicate sites, misaligned
words and out-of-range references. This reader supports the two trusted
HoB build outputs. It does not implement a general MIPS linker.
