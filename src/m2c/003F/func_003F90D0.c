#include "common.h"

s32 *func_00403410();                            /* extern */
s32 func_00403808();                             /* extern */

s32 func_003F90D0(s32 arg0) {
    s32 var_v0;

    if (func_00403808(arg0) != 0) {
        var_v0 = ~*func_00403410(arg0) != 0;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
