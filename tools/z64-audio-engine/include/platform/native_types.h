#ifndef Z64_NATIVE_TYPES_H
#define Z64_NATIVE_TYPES_H

// Force-include before SDK headers in host tests only. Retain the SDK's
// matrices and other typedefs, hiding just its long-based aliases.
#define s32 sdk_long_s32
#define u32 sdk_long_u32
#define vs32 sdk_long_vs32
#define vu32 sdk_long_vu32
#include "ultra64/ultratypes.h"
#undef s32
#undef u32
#undef vs32
#undef vu32

// The game's libc/stdint.h shadows host stdint.h. GCC and Clang provide
// the underlying exact-width types even in freestanding mode.
typedef __INT32_TYPE__ s32;
typedef __UINT32_TYPE__ u32;
typedef volatile s32 vs32;
typedef volatile u32 vu32;

_Static_assert(__CHAR_BIT__ == 8, "eight-bit bytes required");
#define REQUIRE_SIZE(type, bytes) _Static_assert(sizeof(type) == bytes, "unexpected size of " #type)
REQUIRE_SIZE(s8, 1);
REQUIRE_SIZE(u8, 1);
REQUIRE_SIZE(s16, 2);
REQUIRE_SIZE(u16, 2);
REQUIRE_SIZE(s32, 4);
REQUIRE_SIZE(u32, 4);
REQUIRE_SIZE(vs32, 4);
REQUIRE_SIZE(vu32, 4);
REQUIRE_SIZE(s64, 8);
REQUIRE_SIZE(u64, 8);
REQUIRE_SIZE(f32, 4);
REQUIRE_SIZE(f64, 8);
#undef REQUIRE_SIZE

#endif
