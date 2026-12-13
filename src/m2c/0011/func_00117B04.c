#include "common.h"
#include "m2c_macros.h"

void *func_00116B30(void *, void *, unsigned int);
M2C_UNK func_002767F4(s32);
s32 func_00276B68(s32, void *, s32, s32, f32);
f32 func_002773D4(s32, M2C_UNK, M2C_UNK);

f32 func_00117B04(void *arg0, s32 arg1, u32 arg2) {
    u8 sp[32];
    f32 var_f0;
    s32 temp_s0;

    var_f0 = 0.0f;
    temp_s0 = M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0xC);
    if (temp_s0 != 0) {
        func_00116B30(sp, arg0, arg2);
        if (func_00276B68(temp_s0, sp, 0, 0, 1.0f) != 0) {
            func_002767F4(temp_s0);
        }
        var_f0 = func_002773D4(temp_s0, 0, 0);
    }
    return var_f0;
}
