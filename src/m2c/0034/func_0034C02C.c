#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0034ACCC();               /* extern */

void func_0034C02C(void *arg0, s32 arg1, s32 arg2) {
    s32 *temp_t7;
    s32 var_s0;

    var_s0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) > 0) {
        do {
            temp_t7 = (var_s0 * 4) + M2C_FIELD(arg0, s32 *, 4);
            var_s0 += 1;
            func_0034ACCC(*temp_t7, arg1, arg2);
        } while (var_s0 < M2C_FIELD(arg0, s32 *, 8));
    }
}
