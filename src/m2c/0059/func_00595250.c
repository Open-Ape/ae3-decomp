#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0032DD38(s32, s32, M2C_UNK, M2C_UNK);  /* extern */
s32 func_00350B0C(s32);                             /* extern */

void func_00595250(s32 arg0) {
    s32 temp_a1;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_v0 = func_00350B0C(1 << var_s0);
        temp_a1 = var_s0;
        var_s0 += 1;
        if (temp_v0 != 0) {
            func_0032DD38(arg0, temp_a1, 1, 0);
        }
    } while (var_s0 < 2);
}
