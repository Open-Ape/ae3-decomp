#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;

void func_00332ACC(void *self)
{
    f32 velocity;
    f32 position;

    if (M2C_FIELD(self, u8 *, 0x76) == 0) {
        f32 magnitude = M2C_FIELD(self, f32 *, 0x78);
        f32 original = magnitude;

        magnitude = __builtin_fabsf(magnitude);
        if (magnitude > 0.0f) {
            velocity = M2C_FIELD(self, f32 *, 0x7C);
            position = original + (velocity * D_00635488);
            M2C_FIELD(self, f32 *, 0x78) = position;
            M2C_FIELD(self, f32 *, 0x7C) = (f32) ((velocity - (position * 12.0f)) * 0.6f);
            if (M2C_FIELD(self, u8 *, 0x75) == 0 && position < 0.0001f) {
                M2C_FIELD(self, f32 *, 0x78) = 0.0f;
                M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *, s32), 0x30)(self, 0);
            }
        }
        M2C_FIELD(M2C_FIELD(self, void **, 0), void (**)(void *), 0x2C)(self);
    }
}
