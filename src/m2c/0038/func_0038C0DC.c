#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCPS_15096
extern f32 D_00635484;

f32 func_0038C0DC(void *arg0) {
    f32 frame;
    f32 length;

    switch (M2C_FIELD(arg0, s32 *, 0x10)) {
    case 0:
        frame = M2C_FIELD(arg0, f32 *, 8);
        length = M2C_FIELD(arg0, f32 *, 0xC);
        if (length <= frame) {
            M2C_FIELD(arg0, f32 *, 8) = length;
            M2C_FIELD(arg0, s8 *, 5) = 1;
        } else {
            M2C_FIELD(arg0, f32 *, 8) = frame + 59.94f / D_00635484;
        }
        break;
    case 1:
        frame = M2C_FIELD(arg0, f32 *, 8);
        length = M2C_FIELD(arg0, f32 *, 0xC);
        if (length <= frame) {
            M2C_FIELD(arg0, f32 *, 8) = frame - length;
        } else {
            M2C_FIELD(arg0, f32 *, 8) = frame + 59.94f / D_00635484;
        }
        break;
    }
    return M2C_FIELD(arg0, f32 *, 8);
}
#else
f32 func_0038C0DC(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f2_2;
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x10);
    if (temp_t6 == 0) goto clamp;
    if (temp_t6 == 1) goto wrap;
done:
    return M2C_FIELD(arg0, f32 *, 8);
clamp:
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 8) + 1.0f;
    M2C_FIELD(arg0, f32 *, 8) = temp_f0_2;
    if (temp_f2_2 <= temp_f0_2) {
        M2C_FIELD(arg0, f32 *, 8) = temp_f2_2;
        M2C_FIELD(arg0, s8 *, 5) = 1;
    }
    goto done;
wrap:
    temp_f2 = M2C_FIELD(arg0, f32 *, 0xC);
    temp_f0 = M2C_FIELD(arg0, f32 *, 8) + 1.0f;
    M2C_FIELD(arg0, f32 *, 8) = temp_f0;
    if (temp_f2 <= temp_f0) {
        M2C_FIELD(arg0, f32 *, 8) = (f32) (temp_f0 - temp_f2);
    }
    goto done;
}
#endif
