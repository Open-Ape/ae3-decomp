#include "common.h"
#include "m2c_macros.h"

void func_00349778(void *arg0, s32 arg1, s32 arg2, f32 fparg0) {
    M2C_FIELD(arg0, s32 *, 0x1C) = arg2;
    M2C_FIELD(arg0, f32 *, 0x28) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x2C) = 0.001f;
    M2C_FIELD(arg0, f32 *, 0x24) = 1.0f;
    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
}
