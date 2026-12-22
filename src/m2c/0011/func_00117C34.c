#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00278014(s32);                         /* extern */

void func_00117C34(s32 arg0) {
    s32 *var_s0;
    s32 temp_t7;
    s32 var_s1;

    var_s0 = (s32 *)(arg0 + 0xC);
    var_s1 = 4;
    do {
        temp_t7 = *var_s0;
        var_s0 += 4;
        if (temp_t7 != 0) {
            func_00278014(temp_t7);
        }
        var_s1 -= 1;
    } while (var_s1 >= 0);
}
