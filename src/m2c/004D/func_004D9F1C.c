#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

s32 func_004D9F1C(void *arg0, s128 arg1) {
    s128 *temp_t7;
    s32 temp_t4;
    s32 var_t5;
    s32 var_v0;

    temp_t4 = M2C_FIELD(arg0, s32 *, 0xC);
    var_t5 = 0;
    if (temp_t4 > 0) {
loop_1:
        var_v0 = var_t5;
        temp_t7 = M2C_FIELD(arg0, void **, 8) + (var_t5 << 5);
        var_t5 += 1;
        if (m2c_ee_eq128(*temp_t7, arg1) == 0) {
            if (var_t5 >= temp_t4) {
                goto block_3;
            }
            goto loop_1;
        }
    } else {
block_3:
        var_v0 = 0;
    }
    return var_v0;
}
