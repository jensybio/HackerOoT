#pragma once
#include <cstdint>

namespace assets {
constexpr unsigned base = 0x10000;

struct Region {
    unsigned address, length, padded;
};

class Arena {
    unsigned next = base;
    unsigned limit;

public:
    explicit Arena(unsigned capacity) : limit(capacity) {}

    bool allocate(unsigned size, Region& region) {
        if (!size || next > limit || size > limit - next) return false;
        unsigned pad = (16 - size % 16) % 16;
        if (pad > limit - next - size) return false;
        region = {next, size, size + pad};
        next += region.padded;
        return true;
    }

    void reset() { next = base; }
};

inline bool checkArena() {
    Arena arena(base + 33);
    Region r{};
    if (arena.allocate(0, r) || arena.allocate(UINT32_MAX, r) ||
        !arena.allocate(1, r) || r.address != base || r.padded != 16 ||
        !arena.allocate(16, r) || r.address != base + 16 || arena.allocate(1, r)) return false;
    arena.reset();
    return arena.allocate(32, r) && r.address == base;
}
}
