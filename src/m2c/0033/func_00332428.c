#include "common.h"
#include "m2c_macros.h"

void func_00332428(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 8) = arg1;
    if (arg1 == 1) {
        M2C_FIELD(arg0, s32 *, 0xC) = arg1;
        M2C_FIELD(arg0, s32 *, 0x10) = 0;
    }
}
