#include "common.h"
#include "m2c_macros.h"

s32 func_00370CF8();
M2C_UNK func_00370DEC(s32, s32);

s32 func_00370EE4(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = func_00370CF8(arg0, arg1);
    if (temp_v0 != 0) {
        return func_00370DEC(temp_v0, arg2);
    }
    return 0;
}
