#ifndef Z64_TEST_CHECK_H
#define Z64_TEST_CHECK_H

#include "ultra64.h"
#include "audio.h"

extern int printf(const char* format, ...);

// Keep checks active under -DNDEBUG.
#define CHECK(condition) do { \
    if (!(condition)) { \
        printf("[FAIL] %s:%d %s\n", __FILE__, __LINE__, #condition); \
        return 1; \
    } \
} while (0)

#endif
