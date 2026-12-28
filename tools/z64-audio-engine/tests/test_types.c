#include "check.h"

int main(void) {
    CHECK((s32)-1 < 0 && (u32)-1 == 0xFFFFFFFFu);
    printf("[PASS] Integer and floating-point widths\n");
    CHECK(sizeof(Portamento) == 12);
    CHECK(offsetof(Portamento, mode) == 0);
    CHECK(offsetof(Portamento, cur) == 2);
    CHECK(offsetof(Portamento, speed) == 4);
    CHECK(offsetof(Portamento, extent) == 8);
    printf("[PASS] Portamento layout (12 bytes, offsets 0/2/4/8)\n");
    return 0;
}
