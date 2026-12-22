#include "common.h"
#include "m2c_macros.h"

void func_003A63F0(void *arg0, s128 arg1, s128 arg2) {
    M2C_FIELD(arg0, s128 *, 0x10) = arg1;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    M2C_FIELD(arg0, s128 *, 0x20) = arg2;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
}
