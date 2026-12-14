#include "common.h"
#include "m2c_macros.h"

s32 func_001B8DDC(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x3F8) = 5.0f;
    M2C_FIELD(arg0, f32 *, 0x3FC) = (f32) 0.1f;
    return 0;
}
