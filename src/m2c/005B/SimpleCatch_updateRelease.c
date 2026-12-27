#include "common.h"
#include "m2c_macros.h"

void *PlayerSwimming_create(s32, u8, f32);
s32 playerState_createResting();

static inline f32 Trunc(f32 x)
{
    /* matching device: truncate and convert within FPU */
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(x) : "f"(x));
    return x;
}

/* Advances the stored angle by a quarter degree per frame until the release timer expires, then returns a swimming or
 * resting state. */
s32 SimpleCatch_updateRelease(void *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 var_f1;
    s32 temp_t7;
    void *temp_t6;

    f32 *angle = (f32 *)((u8 *)arg0 + 0x54);
    temp_f1 = *angle + (M2C_FIELD(arg0, f32 *, 0x58) * 0.0043633226f);
    temp_t6 = M2C_FIELD(arg0, void **, 0x20);
    if (temp_f1 < 0.0f) {
        temp_f1_2 = temp_f1 - 3.1415927f;
        var_f1 = (temp_f1_2 - (Trunc(temp_f1_2 / 6.2831855f) * 6.2831855f)) + 3.1415927f;
    } else {
        temp_f1_3 = temp_f1 + 3.1415927f;
        var_f1 = (temp_f1_3 - (Trunc(temp_f1_3 / 6.2831855f) * 6.2831855f)) - 3.1415927f;
    }
    *angle = var_f1;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x194) - 1;
    M2C_FIELD(arg0, s32 *, 0x194) = temp_t7;
    if (temp_t7 <= 0) {
        if (M2C_FIELD(arg0, u8 *, 0x198) != 0) {
            return (s32)PlayerSwimming_create(M2C_FIELD(temp_t6, s32 *, 4), 0, -1.0f);
        }
        return playerState_createResting(temp_t6, 6, 0);
    }
    return 0;
}
