#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                         /* extern */

void func_0020D110(s32 *arg0) {
    s32 *var_s0;
    s32 temp_t7;
    s32 var_s1;

    var_s0 = arg0;
    var_s1 = 1;
loop_1:
    temp_t7 = *var_s0;
    var_s0 += 1;
    if (temp_t7 == 0) {
        goto block_3;
    }
    func_0041A3B0(temp_t7);
block_3:
    var_s1 -= 1;
    if (var_s1 >= 0) {
        goto loop_1;
    }
    return;
}
