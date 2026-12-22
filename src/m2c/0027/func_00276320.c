#include "common.h"
#include "m2c_macros.h"

s32 func_00256444(s32, s32);                        /* extern */
s32 func_00268AA4(s32);                             /* extern */

u32 func_00276320(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = func_00256444(func_00268AA4(M2C_FIELD(arg0, s32 *, 0x1C)), arg1);
    M2C_FIELD(arg0, s32 *, 0xB8) = temp_v0;
    return (u32) ~temp_v0 >> 0x1F;
}
