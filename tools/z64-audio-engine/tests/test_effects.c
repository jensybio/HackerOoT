#include "check.h"

// Fixed reference points from the NTSC 1.0 table. Do not calculate the
// expected scale by calling the code under test or reading its live table.
int main(void) {
    static const struct {
        const char* name;
        u16 start, speed;
        f32 extent;
        u16 end;
        u8 mode;
        f32 scale;
    } cases[] = {
        { "zero extent", 0, 0x4000, 0, 0x4000, 1, 1.0f },
        { "zero speed", 0x4000, 0, 1, 0x4000, 1, 1.418078f },
        { "first step", 0, 0x100, 1, 0x100, 1, 1.005473f },
        { "midpoint", 0x3F00, 0x100, 1, 0x4000, 1, 1.418078f },
        { "last active step", 0x7D00, 0x100, 1, 0x7E00, 1, 1.989114f },
        { "completion", 0x7E00, 0x100, 1, 0x7F00, 0, 2.0f },
        { "overshoot", 0x7E00, 0x300, 1, 0x8100, 0, 2.0f },
        { "downward glide", 0, 0x4000, -0.5f, 0x4000, 1, 0.790961f },
    };
    for (unsigned i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        Portamento p = { 1, cases[i].start, cases[i].speed, cases[i].extent };
        f32 scale = Audio_GetPortamentoFreqScale(&p);
        f32 error = scale - cases[i].scale;
        if (!(error >= -0.000001f && error <= 0.000001f) ||
            p.cur != cases[i].end || p.mode != cases[i].mode) {
            printf("[FAIL] %s scale=%f cur=%04x mode=%u\n", cases[i].name,
                   (double)scale, (unsigned)p.cur, (unsigned)p.mode);
            return 1;
        }
    }
    Portamento p = { 1, 0, 0x80, 1.0f };
    CHECK(Audio_GetPortamentoFreqScale(&p) == 1.0f && p.cur == 0x80);
    CHECK(Audio_GetPortamentoFreqScale(&p) == 1.005473f && p.cur == 0x100);
    CHECK(p.mode == 1);
    printf("[PASS] Original portamento function and table (9 scenarios)\n");
    return 0;
}
