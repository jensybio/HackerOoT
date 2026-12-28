#ifndef Z64_COMMAND_H
#define Z64_COMMAND_H

#include "ultra64.h"

// Encode numeric command words, independent of host byte and bitfield order.
static inline void Z64_WriteCommand(u8 out[8], const Acmd* cmd) {
    for (unsigned i = 0; i < 4; i++) {
        unsigned shift = 24 - 8 * i;
        out[i] = (u8)(cmd->words.w0 >> shift);
        out[4 + i] = (u8)(cmd->words.w1 >> shift);
    }
}

#endif
