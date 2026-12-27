#include "common.h"

/* GS register packing helper: x | y << 16 (library code, EE GCC 3.2 030926) */
u64 gs_packUv(s32 x, s32 y) {
    return (u64)x | ((u64)y << 16);
}
