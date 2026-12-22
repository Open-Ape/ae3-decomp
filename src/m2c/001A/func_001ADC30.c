#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027651C(void *, s32);                 /* extern */
s32 func_00276530(void *);                          /* extern */

void func_001ADC30(s32 arg0, s32 arg1, void *arg2) {
    s32 var_a1;

    if (M2C_FIELD(arg2, s32 *, 0x708) != 0) {
        var_a1 = (func_00276530(M2C_FIELD(arg2, void **, 0x48)) ^ 1) & 0xFF;
    } else {
        var_a1 = 1;
    }
    func_0027651C(M2C_FIELD(arg2, void **, 0x48), var_a1);
}
