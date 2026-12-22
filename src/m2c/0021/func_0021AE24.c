#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00415170(M2C_UNK *);                   /* extern */
M2C_UNK func_004151F8(M2C_UNK *);                   /* extern */
extern M2C_UNK D_0073B4A0;

void func_0021AE24(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 ^ 0xFFFF;
    if ((temp_s0 | (arg0 ^ 1)) == 0) {
        func_00415170(&D_0073B4A0);
    }
    if ((temp_s0 | arg0) == 0) {
        func_004151F8(&D_0073B4A0);
    }
}
