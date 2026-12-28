#pragma once
#include <algorithm>
#include <array>
#include <cstdint>
#include "task.h"

namespace reference {
using Window = std::array<uint8_t, Z64_WINDOW>;
constexpr unsigned left = Z64_LEFT - Z64_DMEM;
constexpr unsigned right = Z64_RIGHT - Z64_DMEM;
constexpr unsigned dest = Z64_DEST - Z64_DMEM;
static_assert(dest + 3 * Z64_CHANNEL_BYTES <= Z64_WINDOW);

inline void sample(Window& w, unsigned offset, int value) {
    uint16_t bits = static_cast<uint16_t>(value);
    w[offset] = bits >> 8;
    w[offset + 1] = bits & 255;
}

// VMULF starts with a rounding bias, then VMACF accumulates before saturation.
// Use wide scalar arithmetic and explicit floor division for negative sums.
inline int mix(int src, int dst, int gain) {
    int64_t total = int64_t(dst) * 32767 + int64_t(src) * gain + 16384;
    int scaled = total >= 0 ? total / 32768 : -((-total + 32767) / 32768);
    return std::clamp(scaled, -32768, 32767);
}

inline Window prepare(Window& input, Operation op, int parameter) {
    constexpr int a[] = {30000, -30000, 32767, -32768, 1, -1, 3, -3,
                         1000, -1000, 0, 0, 32767, -32768, 16384, -16384};
    constexpr int b[] = {10000, -10000, 32767, -32768, 0, 0, 0, 0,
                         -1000, 1000, 32767, -32768, -1, 1, 123, -123};
    for (unsigned i = 0; i < input.size(); ++i) input[i] = (i * 37 + i / 17 + 13) % 251;
    for (unsigned i = 0; i < Z64_CHANNEL_BYTES / 2; ++i) {
        sample(input, left + 2*i, a[i % 16] / (1 + int(i / 16)));
        sample(input, right + 2*i, b[i % 16] / (1 + int(i / 16)));
    }
    Window expected = input;
    if (op == MOVE || op == DUPLICATE) {
        int count = op == MOVE ? 1 : parameter;
        int length = op == MOVE ? parameter : 128;
        for (int i = 0; i < count; ++i)
            std::copy_n(input.begin() + left, length, expected.begin() + dest + i * length);
        return expected;
    }
    for (unsigned i = 0; i < Z64_CHANNEL_BYTES / 2; ++i) {
        int l = a[i % 16] / (1 + int(i / 16));
        int r = b[i % 16] / (1 + int(i / 16));
        if (op == ADD) r = std::clamp(l + r, -32768, 32767);
        if (op == MIX || op == PIPELINE) r = mix(l, r, parameter);
        sample(expected, right + 2*i, r);
        if (op == INTERLEAVE || op == PIPELINE) {
            sample(expected, dest + 4*i, l);
            sample(expected, dest + 4*i + 2, r);
        }
    }
    return expected;
}
}
