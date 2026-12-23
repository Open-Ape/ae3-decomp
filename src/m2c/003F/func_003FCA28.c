#include "common.h"
#include "m2c_macros.h"

s32 *func_00403410(s32);
s32 func_00403808(s32);
s32 DIntr();
M2C_UNK EIntr();

s32 func_003FCA28(s32 arg0) {
    s32 temp_s1;
    s32 var_s2;

    var_s2 = 0;
    temp_s1 = DIntr();
    if (func_00403808(arg0) != 0) {
        var_s2 = *func_00403410(arg0);
    }
    if (temp_s1 != 0) {
        EIntr();
    }
    return var_s2;
}
