#include "common.h"
#include "m2c_macros.h"

s32 func_0023A024(void *, s128, s128, f32);                                /* extern */

s32 *func_00239DAC(void *arg0, s128 arg1, s128 arg1b, s32 *arg2, s32 *arg3, f32 fparg0) {
    s32 *var_s0;
    s32 temp_t7;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;

    var_s0 = arg2;
    if ((arg2 != arg3) && !((func_0023A024(arg0, arg1, arg1b, fparg0) ^ 1) & 0xFF)) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x20);
        if (temp_t7 != 0) {
            *var_s0 = temp_t7;
            var_s0 += 1;
        }
        temp_a0 = M2C_FIELD(arg0, void **, 0x24);
        if (temp_a0 != NULL) {
            var_s0 = func_00239DAC(temp_a0, arg1, arg1b, var_s0, arg3, fparg0);
        }
        temp_a0_2 = M2C_FIELD(arg0, void **, 0x28);
        if (temp_a0_2 != NULL) {
            var_s0 = func_00239DAC(temp_a0_2, arg1, arg1b, var_s0, arg3, fparg0);
        }
        temp_a0_3 = M2C_FIELD(arg0, void **, 0x2C);
        if (temp_a0_3 != NULL) {
            var_s0 = func_00239DAC(temp_a0_3, arg1, arg1b, var_s0, arg3, fparg0);
        }
    }
    return var_s0;
}
