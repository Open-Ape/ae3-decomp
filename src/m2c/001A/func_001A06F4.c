#include "common.h"
#include "m2c_macros.h"

s32 func_001A06F4(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 8) = (f32) 2.0f;
    return 1;
}
