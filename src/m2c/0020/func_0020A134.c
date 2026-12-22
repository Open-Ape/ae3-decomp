#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A5C10;
extern M2C_UNK D_006ADB48;
extern M2C_UNK *D_0073B3C8;

void func_0020A134(s32 arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 ^ 0xFFFF;
    if ((temp_a1 | (arg0 ^ 1)) == 0) {
        D_0073B3C8 = &D_006ADB48;
    }
    if ((temp_a1 | arg0) == 0) {
        D_0073B3C8 = &D_006A5C10;
    }
}
