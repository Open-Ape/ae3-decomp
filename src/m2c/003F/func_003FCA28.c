#include "common.h"
#include "m2c_macros.h"

s32 *func_00403410(s32);                            /* extern */
s32 func_00403808(s32);                             /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */

s32 func_003FCA28(s32 arg0) {
    s32 temp_s1;
    s32 var_s2;

    var_s2 = 0;
    temp_s1 = DIntr();
    if (func_00403808(arg0) != 0) {
        var_s2 = *func_00403410(arg0);
    }
    if (temp_s1 != 0) {
        func_0043FBF0();
    }
    return var_s2;
}
