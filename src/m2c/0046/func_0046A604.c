#include "common.h"
#include "m2c_macros.h"
void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);

void func_0046A604(void *self)
{
    s32 state = -1;
    if (!M2C_FIELD(self, u8 *, 0x78) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f))
        state = M2C_FIELD(self, s32 *, 0x60);
    switch (state) {
    case 0: {
        void *p = M2C_FIELD(self, void **, 0x138);
        f32 duration = 1.0f;
        f32 zero = 0.0f;
        M2C_FIELD(p, f32 *, 0x130) = zero;
        /* matching device: the inlined transition compares two identical zero endpoints. */
        if (duration <= zero || zero == zero) {
            M2C_FIELD(p, f32 *, 0x12C) = zero;
            M2C_FIELD(p, f32 *, 0x134) = zero;
        } else {
            M2C_FIELD(p, f32 *, 0x134) = duration;
            M2C_FIELD(p, f32 *, 0x138) = zero;
        }
        func_001043E8(M2C_FIELD(self, void **, 0x13C), 1, 1);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 1.0f;
        break;
    }
    case 1:
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 3.0f;
        break;
    case 2:
        func_00104470(self, 1);
        break;
    case -1:
    case 3:
    default:
        break;
    }
}
