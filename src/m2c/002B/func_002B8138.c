#include "common.h"
#include "m2c_macros.h"

s32 func_002B5BF4(s32, s32);
s32 func_002B5C08(void *, s32);                     /* extern */

s32 func_002B8138(void *arg0) {
    s32 var_t6;

    var_t6 = 0;
    if (M2C_FIELD(arg0, u8 *, 0x190) == 0) {
        M2C_FIELD(arg0, f32 *, 0x170) = 0.05f;
        M2C_FIELD(arg0, u8 *, 0x190) = 1U;
        M2C_FIELD(arg0, s32 *, 0x174) = func_002B5C08(arg0, func_002B5BF4((s32) arg0, M2C_FIELD(arg0, s32 *, 0x17C)));
        var_t6 = 1;
        M2C_FIELD(arg0, f32 *, 0x1F8) = 1.0f;
        M2C_FIELD(arg0, f32 *, 0x1C0) = 2.0f;
        M2C_FIELD(arg0, f32 *, 0x1C4) = 0.23f;
    }
    return var_t6;
}
