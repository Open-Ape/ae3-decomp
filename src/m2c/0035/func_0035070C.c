#include "common.h"
#include "m2c_macros.h"

void *func_00238BF8();                       /* extern */
s32 func_00350754();                          /* extern */

void func_0035070C(void *arg0, s128 arg1) {
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, void **, 0x40) = func_00238BF8(arg1);
    if (func_00350754(var_s0) != 0) {
        M2C_FIELD(var_s0, f32 *, 0x44) = (f32) M2C_FIELD(M2C_FIELD(var_s0, void **, 0x40), f32 *, 4);
    }
}
