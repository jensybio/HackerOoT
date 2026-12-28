#include "check.h"
#include "../include/platform/command.h"

int main(void) {
    const u8 expected[] = { 0x02, 0x00, 0x03, 0x40, 0x00, 0x00, 0x01, 0x20 };
    Acmd cmd = { 0 };
    u8 output[8];
    CHECK(sizeof(Acmd) == 8 && offsetof(Awords, w1) == 4);
    aClearBuffer(&cmd, 0x340, 0x120);
    CHECK(cmd.words.w0 == 0x02000340u);
    CHECK(cmd.words.w1 == 0x00000120u);
    printf("[PASS] aClearBuffer word packing\n");
    Z64_WriteCommand(output, &cmd);
    for (unsigned i = 0; i < sizeof(expected); i++) {
        CHECK(output[i] == expected[i]);
    }
    // Exercise every byte lane, including the high bit.
    cmd.words.w0 = 0x8091A2B3u;
    cmd.words.w1 = 0xC4D5E6F7u;
    Z64_WriteCommand(output, &cmd);
    for (unsigned i = 0; i < sizeof(output); i++) {
        CHECK(output[i] == 0x80 + i * 0x11);
    }
    printf("[PASS] Big-endian command serialization\n");
    return 0;
}
