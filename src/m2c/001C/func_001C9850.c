#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001C9DA0(void *, s32, s32);            /* extern */
s32 func_002BB0D0();                                /* extern */
s32 func_002BB0F4(s32);                             /* extern */

s32 func_001C9850(void *arg0) {
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v0;
    s32 var_s1;

    temp_v0 = func_002BB0D0();
    var_s1 = 0;
    if (temp_v0 > 0) {
        do {
            temp_a2 = func_002BB0F4(var_s1);
            temp_a1 = M2C_FIELD(arg0, s32 *, 4) + (var_s1 * 0x260);
            var_s1 += 1;
            func_001C9DA0(arg0, temp_a1, temp_a2);
        } while (var_s1 < temp_v0);
    }
    return temp_v0;
}
