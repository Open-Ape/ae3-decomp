#include "common.h"
#include "m2c_macros.h"

s32 func_001A3354(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x6B4) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + 0x1A0);
    return 0;
}
