#include "common.h"
#include "m2c_macros.h"

void func_00109680(void *arg0, s32 arg1, s128 arg2, s32 arg3, s32 arg4, f32 fparg0) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = arg2;
    M2C_FIELD(arg0, f32 *, 4) = fparg0;
    M2C_FIELD(arg0, s32 *, 8) = arg3;
    M2C_FIELD(arg0, s32 *, 0xC) = arg4;
    M2C_FIELD(arg0, s32 *, 0x80) = 1;
}
