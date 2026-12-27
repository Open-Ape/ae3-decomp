#include "common.h"

/* GS register packing helper: x | y << 16 | z << 32 (library code, EE GCC 3.2 030926) */
u64 gs_packXyz(s32 x, s32 y, s32 z) {
    return (u64)x | ((u64)y << 16) | ((u64)z << 32);
}
