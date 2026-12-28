# Local RSP asset memory

The disposable hello.z64a packet begins with Z64A and three big-endian
32-bit byte lengths. The compressed sample, book including its header and
loop follow consecutively. No host addresses or padding are serialized.

Reserve physical offsets below 0x10000 for the runner. Allocate upwards
in the existing 8 MiB virtual RDRAM, checking remaining capacity before
each addition. Pad with zeros to 16 bytes. Reset rewinds allocation.
The runner checks exhaustion, overflow, alignment and reuse.

Use the runtime's word-swapped mapping only at the RDRAM boundary.
Each task loads up to 1024 bytes into DMEM at 0x580 and saves to RDRAM
at 0x6000. Compare all backing memory with a copy updated from the packet
after every task. Padding participates in the comparison. The decoder must
use the original lengths.
