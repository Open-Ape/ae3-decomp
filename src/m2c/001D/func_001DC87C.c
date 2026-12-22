#include "common.h"
#include "m2c_macros.h"

s32 func_0043AE68();                    /* extern */
M2C_UNK func_0043B0F8();                         /* extern */
M2C_UNK func_0043B270();           /* extern */
s32 func_0043B720();               /* extern */

s32 func_001DC87C(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 temp_s1;
    s32 temp_v0;

    temp_s1 = (arg4);
    temp_v0 = func_0043AE68(arg2, 3);
    if (temp_v0 < 0) {
        *arg1 = temp_v0;
    } else {
        if (temp_s1 != 0) {
            func_0043B270(temp_v0, temp_s1, 0);
        }
        *arg1 = func_0043B720(temp_v0, arg3, (arg5));
        func_0043B0F8(temp_v0);
    }
    return 1;
}
