#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027651C();                    /* extern */
s32 func_00276530();                             /* extern */

void func_001ADD6C(s32 arg0, s32 arg1, void *arg2) {
    s32 var_a1;

    if (M2C_FIELD(arg2, s32 *, 0x708) != 0) {
        var_a1 = (func_00276530(M2C_FIELD(arg2, s32 *, 0x48)) ^ 1) & 0xFF;
    } else {
        var_a1 = 1;
    }
    func_0027651C(M2C_FIELD(arg2, s32 *, 0x48), var_a1);
}
