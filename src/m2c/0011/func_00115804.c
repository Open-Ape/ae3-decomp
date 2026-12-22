#include "common.h"
#include "m2c_macros.h"

void func_00115804(s32 arg0, s128 arg1, s32 arg2) {
    M2C_FIELD(((arg2 * 0x30) + arg0), s128 *, 0x10) = arg1;
}
