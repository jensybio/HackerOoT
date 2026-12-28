#include "task.h"
#include "../include/platform/command.h"

void Z64_BuildTaskCommands(unsigned char* bytes) {
    Acmd commands[3];
    aLoadBuffer(&commands[0], Z64_INPUT, Z64_DMEM, Z64_LENGTH);
    aClearBuffer(&commands[1], Z64_DMEM + Z64_EDGE, Z64_CLEAR);
    aSaveBuffer(&commands[2], Z64_DMEM, Z64_OUTPUT, Z64_LENGTH);
    for (unsigned i = 0; i < 3; i++) {
        Z64_WriteCommand(bytes + 8 * i, &commands[i]);
    }
}

// Round-trip a whole scratch window so the caller can verify adjacent bytes.
unsigned Z64_BuildVerification(unsigned char* bytes, enum Operation op, int parameter) {
    Acmd commands[Z64_MAX_COMMANDS];
    unsigned n = 0;
    aLoadBuffer(&commands[n++], Z64_INPUT, Z64_DMEM, Z64_WINDOW);
    switch (op) {
        case MOVE:
            aDMEMMove(&commands[n++], Z64_LEFT, Z64_DEST, parameter);
            break;
        case DUPLICATE:
            aDuplicate(&commands[n++], parameter, Z64_LEFT, Z64_DEST);
            break;
        case INTERLEAVE:
            aInterleave(&commands[n++], Z64_DEST, Z64_LEFT, Z64_RIGHT, Z64_CHANNEL_BYTES);
            break;
        case ADD:
            aAddMixer(&commands[n++], Z64_CHANNEL_BYTES, Z64_LEFT, Z64_RIGHT, 0x7FFF);
            break;
        case MIX:
            aMix(&commands[n++], Z64_CHANNEL_BYTES >> 4, parameter, Z64_LEFT, Z64_RIGHT);
            break;
        case PIPELINE:
            aMix(&commands[n++], Z64_CHANNEL_BYTES >> 4, parameter, Z64_LEFT, Z64_RIGHT);
            aInterleave(&commands[n++], Z64_DEST, Z64_LEFT, Z64_RIGHT, Z64_CHANNEL_BYTES);
            break;
    }
    aSaveBuffer(&commands[n++], Z64_DMEM, Z64_OUTPUT, Z64_WINDOW);
    for (unsigned i = 0; i < n; ++i) {
        Z64_WriteCommand(bytes + 8 * i, &commands[i]);
    }
    return n * 8;
}

void Z64_BuildTransfer(unsigned char* bytes, unsigned address, unsigned length) {
    Acmd cmd;
    aLoadBuffer(&cmd, address, Z64_DMEM, length);
    Z64_WriteCommand(bytes, &cmd);
    aSaveBuffer(&cmd, Z64_DMEM, Z64_OUTPUT, length);
    Z64_WriteCommand(bytes + 8, &cmd);
}

// Coefficients and persistent state have separate RDRAM scratch slots.
void Z64_BuildDecode(unsigned char* bytes, unsigned frames, unsigned bookBytes, int first, int small) {
    Acmd cmds[5];
    aLoadADPCM(&cmds[0], bookBytes, Z64_BOOK);
    aLoadBuffer(&cmds[1], Z64_INPUT, Z64_DMEM, (frames * (small ? 5 : 9) + 15) & ~15u);
    aSetBuffer(&cmds[2], 0, Z64_DMEM, Z64_DEST, frames * 32);
    aADPCMdec(&cmds[3], (first ? A_INIT : A_CONTINUE) | (small ? 4 : 0), Z64_HISTORY);
    // Skip the 16 samples of history prepended by aspMain.
    aSaveBuffer(&cmds[4], Z64_DEST + 32, Z64_OUTPUT, frames * 32);
    for (unsigned i = 0; i < 5; ++i) Z64_WriteCommand(bytes + 8 * i, &cmds[i]);
}
