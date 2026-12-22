#include "common.h"
#include "m2c_macros.h"

s32 func_0025F0CC();                                /* extern */
M2C_UNK *func_0025F26C();                   /* extern */
M2C_UNK func_0035AB88();           /* extern */
extern s8 D_0073F830;
extern M2C_UNK D_0073F840;

M2C_UNK *func_00275D5C(s32 arg0, s32 arg1) {
    M2C_UNK *var_v0;
    s32 temp_s0;

    temp_s0 = M2C_FIELD(((arg1 * 0x4C) + arg0), s32 *, 0xFC);
    if (D_0073F830 == 0) {
        func_0035AB88(&D_0073F840, NULL);
        D_0073F830 = 1;
    }
    if (temp_s0 >= 0) {
        var_v0 = func_0025F26C(func_0025F0CC(), temp_s0);
    } else {
        var_v0 = &D_0073F840;
    }
    return var_v0;
}
