#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0050AD20(s32);                         /* extern */

void func_0050AEC0(s32 arg0, s32 arg1) {
    s32 var_s0;

    var_s0 = arg0;
    if (arg0 != arg1) {
        do {
            func_0050AD20(var_s0);
            var_s0 += 0x10;
        } while (var_s0 != arg1);
    }
}
