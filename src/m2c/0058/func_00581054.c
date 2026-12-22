#include "common.h"
#include "m2c_macros.h"

s32 *func_0041B8B0();                            /* extern */

void func_00581054(void *arg0, u32 arg1) {
    s32 *var_v0;
    u32 var_t6;

    M2C_FIELD(arg0, u32 *, 0) = arg1;
    var_v0 = func_0041B8B0(arg1 * 4);
    M2C_FIELD(arg0, s32 **, 4) = var_v0;
    if (arg1 != 0) {
        var_t6 = 0;
        do {
            *var_v0 = 0;
            var_t6 += 1;
            var_v0 += 1;
        } while (var_t6 < arg1);
    }
}
