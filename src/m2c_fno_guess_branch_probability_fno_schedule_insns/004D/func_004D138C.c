/* matching device: -Os -G0 -fno-guess-branch-probability -fno-schedule-insns keep the branch order and the frame loads. */
#include "common.h"
#include "m2c_macros.h"

f32 func_00202A5C(f32, f32, f32);
s32 func_00202C10(void);

void func_004D138C(void *arg0)
{
    s32 enabled;
    s32 duration;
    f32 step;

    enabled = 0;
    if (M2C_FIELD(arg0, u8 *, 0x58) != 0) {
        enabled = M2C_FIELD(arg0, s32 *, 4) == 1;
    }
    duration = 0;
    if (enabled != 0) {
        duration = func_00202C10();
    }
    if (duration != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x59) != 0) {
            step = 0.5f;
            step /= (f32) duration;
            M2C_FIELD(arg0, f32 *, 0x5C) = func_00202A5C(M2C_FIELD(arg0, f32 *, 0x5C), step, 0.01f);
        } else {
            step = 1.0f;
            M2C_FIELD(arg0, f32 *, 0x5C) = func_00202A5C(M2C_FIELD(arg0, f32 *, 0x5C), step, 0.2f);
        }
    } else {
        step = 1.0f;
        M2C_FIELD(arg0, f32 *, 0x5C) = func_00202A5C(M2C_FIELD(arg0, f32 *, 0x5C), step, 0.01f);
    }
    M2C_FIELD(arg0, _Bool *, 0x59) = 1U;
}
