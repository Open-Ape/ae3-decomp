#include "common.h"
#include "m2c_macros.h"

f32 func_001E74AC(s32, f32);                        /* extern */
s32 func_003704E8(s32);                             /* extern */
s32 func_0037052C(s32, s32);                        /* extern */

f32 func_0038BB7C(s32 arg0, s32 arg1, f32 fparg0) {
    s32 temp_a1;
    void *temp_s0;

    temp_a1 = arg1 << 5;
    temp_s0 = temp_a1 + arg0;
    if (M2C_FIELD(temp_s0, u8 *, 0) != 0) {
        if (func_0037052C(M2C_FIELD(temp_s0, s32 *, 0xC), temp_a1) & 0xFF) {
            return func_001E74AC(func_003704E8(M2C_FIELD(temp_s0, s32 *, 0xC)), fparg0);
        }
        return 0.0f;
    }
    return 0.0f;
}
