#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00627718();                /* extern */

s32 *func_005B4CE0(s32 *arg0, s32 *arg1, s32 *arg2) {
    s32 n;

    for (n = arg1 - arg0; n > 0; n--) {
        func_00627718(arg2, arg0);
        arg0++;
        arg2++;
    }
    return arg2;
}
