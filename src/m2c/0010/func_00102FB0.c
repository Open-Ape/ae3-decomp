#include "common.h"
#include "m2c_macros.h"

s32 func_00102FB0(void *arg0) {
    u8 *p;
    s32 size;

    if (arg0 == NULL) {
        goto block_5;
    }
    p = (u8 *)arg0 - 8;
    size = ((s32 *)arg0)[-1];
    if (!(size & 2)) {
        goto block_3;
    }
    return (size & ~3) - 8;
block_3:
    if (!(*(s32 *)(p + (size & ~1) + 4) & 1)) {
        goto block_5;
    }
    return (size & ~3) - 4;
block_5:
    return 0;
}
