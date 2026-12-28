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
