#include "common.h"
#include "m2c_macros.h"

void *func_00101584(s32);                           /* extern */
M2C_UNK memmove(void *, s32, s32);            /* extern */
void *func_0044E280(s32);                           /* extern */

void *func_0050962C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s0;
    void *var_s0;
    void *var_v0;

    temp_s0 = arg1 * 4;
    if (arg1 != 0) {
        var_v0 = func_00101584(temp_s0);
        if (var_v0 == NULL) {
            var_v0 = func_0044E280(temp_s0);
        }
        var_s0 = var_v0;
    } else {
        var_s0 = NULL;
    }
    memmove(var_s0, arg2, arg3 - arg2);
    return var_s0;
}
