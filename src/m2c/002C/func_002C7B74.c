#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;

s32 func_002C7B74(void *arg0) {
    f32 temp_f0;
    s32 temp_t7;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x240) - (D_00635488 * M2C_FIELD(arg0, f32 *, 0x270));
    M2C_FIELD(arg0, f32 *, 0x240) = temp_f0;
    if ((temp_f0 < 0.0f) && (M2C_FIELD(arg0, s32 *, 0x274) == 0)) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x280);
        if (!(temp_t7 & 2)) {
            M2C_FIELD(arg0, s32 *, 0x280) = (s32) (temp_t7 | 2);
            M2C_FIELD(arg0, f32 *, 0x240) = 8.0f;
            M2C_FIELD(arg0, s32 *, 0x288) = 0x20;
            M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
            return 1;
        }
    }
    return 0;
}
