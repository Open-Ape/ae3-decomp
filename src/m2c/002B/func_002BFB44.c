#include "common.h"
#include "m2c_macros.h"

void func_002BFB44(void *arg0, s128 arg1, s128 arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(arg0, s128 *, 0) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = arg2;
    M2C_FIELD(arg0, s32 *, 0x30) = arg3;
    M2C_FIELD(arg0, s32 *, 0x34) = arg4;
}
