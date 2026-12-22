#include "common.h"

s32 func_00236508();                                /* extern */
s32 func_002369F4();                                /* extern */

s32 func_00236B44(void) {
    s32 var_t7;

    var_t7 = 0;
    if (func_002369F4() == 0) {
        var_t7 = func_00236508() == 0;
    }
    return var_t7;
}
