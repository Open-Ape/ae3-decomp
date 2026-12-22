#include "common.h"

s128 func_003336D0(s32);                            /* extern */
s128 func_00333704(s32);                            /* extern */
s32 func_0033FC64();                                /* extern */

s32 func_0033FB88(s32 arg0, s32 arg1, s128 *arg2, s128 *arg3) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = func_0033FC64(arg0, arg1);
    if (temp_v0 != 0) {
        *arg2 = func_003336D0(temp_v0);
        *arg3 = func_00333704(temp_v0);
        var_v0 = 1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
