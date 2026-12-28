#ifndef Z64_TEST_TASK_H
#define Z64_TEST_TASK_H

// Physical RDRAM offsets, independent of host pointers.
enum {
    Z64_BOOK = 0x7000,
    Z64_HISTORY = 0x7200,
    Z64_INPUT = 0x5000,
    Z64_OUTPUT = 0x6000,
    Z64_DMEM = 0x580,
    Z64_EDGE = 32,
    Z64_CLEAR = 288,
    Z64_LENGTH = Z64_CLEAR + 2 * Z64_EDGE,
    Z64_COMMAND_BYTES = 3 * 8,
    Z64_WINDOW = 1024,
    Z64_LEFT = 0x600,
    Z64_RIGHT = 0x700,
    Z64_DEST = 0x800,
    Z64_CHANNEL_BYTES = 128,
    Z64_MAX_COMMANDS = 5
};

enum Operation { MOVE, DUPLICATE, INTERLEAVE, ADD, MIX, PIPELINE };

#ifdef __cplusplus
extern "C" {
#endif
unsigned Z64_BuildVerification(unsigned char* bytes, enum Operation op, int parameter);
void Z64_BuildDecode(unsigned char* bytes, unsigned frames, unsigned bookBytes, int first, int small);
void Z64_BuildTransfer(unsigned char* bytes, unsigned address, unsigned length);
void Z64_BuildTaskCommands(unsigned char* bytes);
#ifdef __cplusplus
}
#endif
#endif
