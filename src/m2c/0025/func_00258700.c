#include "common.h"
#include "m2c_macros.h"

void func_00258700(void *arg0, s32 arg1, s128 arg2) {
    M2C_FIELD(((arg1 * 0x10) + arg0), s128 *, 0x1A0) = arg2;
}
