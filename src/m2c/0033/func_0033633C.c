#include "common.h"
#include "m2c_macros.h"

s32 func_00335FD4();  /* extern */
s32 func_00336048();                             /* extern */
s32 func_0033613C();                             /* extern */
s32 func_00344C58();                             /* extern */
s32 func_00344CAC();                             /* extern */
s32 func_00344CF4();                             /* extern */

s32 func_0033633C(void *arg0) {
    s32 temp_s0;
    s32 var_s1;
    s32 var_v0;

    var_s1 = 0;
    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    if (func_00344CF4(temp_s0) != 0) {
        var_v0 = func_00336048(temp_s0);
        goto block_2;
    }
    if (func_00344CAC(temp_s0) != 0) {
        var_v0 = func_0033613C(temp_s0);
        goto block_2;
    }
    if (func_00344C58(temp_s0) != 0) {
        var_v0 = func_00335FD4(temp_s0, 4, 0, 0);
block_2:
        var_s1 = var_v0;
    }
    return var_s1;
}
