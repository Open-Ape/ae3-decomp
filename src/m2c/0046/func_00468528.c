#include "common.h"
#include "m2c_macros.h"

extern u8 D_00698E48;
extern s128 D_0072DDC0;
s32 func_0036F508(void *, s32, s32);
s32 func_001082F4(void);
s32 func_00468D78(void *);

s32 func_00468528(void *self)
{
    f32 value;
    s32 state;
    s32 previous;
    /* matching device: reuse t6 for the second state read and the shared result. */
    register s32 choice asm("t6");

    if (M2C_FIELD(self, u8 *, 0x145) == 0) {
        choice = 6;
        if (M2C_FIELD(self, f32 *, 0x148) >= 88.0f)
            goto result;
        state = M2C_FIELD(self, s32 *, 0x58);
        if (state == 11)
            goto seven;
        if (state == 12)
            goto seven;
        choice = 1;
        if (state == 4)
            goto result;
        choice = 3;
        if (state == 7)
            goto result;
        choice = 1;
        if (state == 3)
            goto result;
        if (state == 1)
            choice = func_0036F508(&D_00698E48, 0, 150) < 101 ? state : 3;
        goto result;
    }

    value = M2C_FIELD(self, f32 *, 0x148);
    if (value >= 140.0f) {
        choice = 9;
        if (!(value <= 145.0f))
            choice = 16;
        goto result;
    }

    choice = M2C_FIELD(self, s32 *, 0x58);
    if (choice == 11)
        goto seven;
    if (choice == 12) {
        choice = 7;
        goto result;
    }
    if (func_001082F4() != 0)
        return 9;

    previous = M2C_FIELD(self, s32 *, 0x5C);
    if (previous == 9 || previous == 7) {
        choice = 3;
        M2C_FIELD(self, s128 *, 0x2DD0) = D_0072DDC0;
        goto result;
    }
    {
        f32 right = M2C_FIELD(self, f32 *, 0x2ABC);
        f32 left = M2C_FIELD(self, f32 *, 0x2AB8);
        if (right > left) {
            choice = 8;
            M2C_FIELD(self, f32 *, 0x2ABC) = 0.0f;
            goto result;
        }
    }
    return func_00468D78(self);

seven:
    choice = 7;
result:
    /* matching device: keep the return value in t6 until the shared epilogue. */
    asm("" : "+r"(choice));
    return choice;
}
