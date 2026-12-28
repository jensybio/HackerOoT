#ifndef Z64_TEST_TASK_H
#define Z64_TEST_TASK_H

// Physical RDRAM offsets, independent of host pointers.
enum {
    Z64_INPUT = 0x5000,
    Z64_OUTPUT = 0x6000,
    Z64_DMEM = 0x580,
    Z64_EDGE = 32,
    Z64_CLEAR = 288,
    Z64_LENGTH = Z64_CLEAR + 2 * Z64_EDGE,
    Z64_COMMAND_BYTES = 3 * 8
};

#ifdef __cplusplus
extern "C" {
#endif
void Z64_BuildTaskCommands(unsigned char* bytes);
#ifdef __cplusplus
}
#endif
#endif
