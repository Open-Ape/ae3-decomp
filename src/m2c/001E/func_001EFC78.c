#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001F0268(s32);
s32 func_003704E8(s32);
int func_003705AC(void);
s32 func_001EFC10(void *, s32);                                /* extern */

s32 func_001EFC78(void *arg0, s32 arg1) {
    s32 temp_s0;
    s32 var_v0;

    temp_s0 = func_001EFC10(arg0, arg1);
    var_v0 = func_003705AC();
    if (temp_s0 != var_v0) {
        var_v0 = func_001F0268(func_003704E8(temp_s0));
    }
    return var_v0;
}
