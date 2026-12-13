#include "common.h"
#include "m2c_macros.h"

s32 func_003339C8(s32, s32, M2C_UNK);               /* extern */
f32 func_0034522C(s32);                             /* extern */

s32 func_005976A4(void *arg0) {
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    if (func_0034522C(temp_s0) >= 0.9f) {
        return func_003339C8(temp_s0, M2C_FIELD(arg0, u8 *, 0xB0) == 0, 0);
    }
    return 0;
}
