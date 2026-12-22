#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001E744C();                    /* extern */
s32 func_003704E8();                     /* extern */
s32 func_0037052C();                        /* extern */

void func_0038B954(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;
    s32 var_s1;
    void *var_s0;

    temp_a1 = arg1 << 5;
    var_s0 = temp_a1 + arg0;
    var_s1 = arg2 & 0xFF;
    if ((M2C_FIELD(var_s0, u8 *, 0) != 0) && (func_0037052C(M2C_FIELD(var_s0, s32 *, 0xC), temp_a1) & 0xFF)) {
        func_001E744C(func_003704E8(M2C_FIELD(var_s0, s32 *, 0xC)), var_s1);
    }
}
