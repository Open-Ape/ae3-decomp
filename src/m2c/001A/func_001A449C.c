#include "common.h"
#include "m2c_macros.h"

s32 func_001A449C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, f32 *, 8) = (f32) 3.0f;
    return 1;
}
