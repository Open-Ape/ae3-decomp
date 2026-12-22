#include "common.h"
#include "m2c_macros.h"

s32 func_003B3D00(void *arg0, s32 arg1) {
    s32 r = M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(arg0, s32 *, 0x14) = (r + arg1 * 0x10 + 0xF) & ~0xF;
    return r;
}
