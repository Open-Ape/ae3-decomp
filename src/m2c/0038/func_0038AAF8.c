#include "common.h"
#include "m2c_macros.h"

void func_0038AAF8(M2C_UNK *arg0, s32 arg1) {
    if (arg1 != 0) {
        if (M2C_FIELD(arg0, s32 *, 8) == arg1) {
            M2C_FIELD(arg0, s8 *, 4) = 0;
            M2C_FIELD(arg0, s32 *, 0xC) = M2C_FIELD(arg0, s32 *, 0xC) + 1;
        } else {
            M2C_FIELD(arg0, s32 *, 8) = arg1;
            M2C_FIELD(arg0, s32 *, 0) = arg1;
            M2C_FIELD(arg0, s32 *, 0xC) = 0;
            M2C_FIELD(arg0, s8 *, 4) = 1;
        }
    } else {
        M2C_FIELD(arg0, s32 *, 8) = 0;
        M2C_FIELD(arg0, s32 *, 0) = 0;
        M2C_FIELD(arg0, s8 *, 4) = 0;
    }
}
