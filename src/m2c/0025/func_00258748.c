#include "common.h"
#include "m2c_macros.h"

void func_00258748(s32 arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(((arg1 * 4) + arg0), s32 *, 0x280) = arg2;
}
