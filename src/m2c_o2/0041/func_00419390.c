#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004193F0(s32, s32, s32);               /* extern */

void func_00419390(s32 arg0, s32 arg1, s32 *arg2) {
    s32 *var_s0;

    var_s0 = arg2;
    if (*arg2 != 0) {
        do {
            func_004193F0(arg0, arg1, *var_s0);
            var_s0 += 1;
        } while (*var_s0 != 0);
    }
}
