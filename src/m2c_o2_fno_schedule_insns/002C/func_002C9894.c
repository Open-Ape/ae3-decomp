/* matching device: -fno-schedule-insns preserves floating-point load order. */
#include "common.h"
#include "m2c_macros.h"

void func_002C6484(void *);
void func_002C773C(void *, s32, f32);
extern f32 D_00635488;

void func_002C9894(void *self)
{
    f32 time;

    time = M2C_FIELD(self, f32 *, 0x23C);
    if (time == 0.0f) {
        M2C_FIELD(self, f32 *, 0x22C) = 0.2f;
        M2C_FIELD(self, f32 *, 0x260) = 0.2f;
        M2C_FIELD(self, f32 *, 0x258) = 3.0f;
        f32 value = -1.0f;
        M2C_FIELD(self, f32 *, 0x25C) = value;
        value = 0.5f;
        M2C_FIELD(self, f32 *, 0x264) = value;
    }
    M2C_FIELD(self, f32 *, 0x23C) = (f32) (time + D_00635488);
    func_002C773C(self, 0x03030303, 0.3f);
    func_002C6484(self);
    if (M2C_FIELD(self, f32 *, 0x23C) > 3.0f) {
        M2C_FIELD(self, f32 *, 0x268) = 0.8f;
        M2C_FIELD(self, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(self, f32 *, 0x26C) = -1.0f;
        M2C_FIELD(self, s32 *, 0x288) = 0x19;
    }
}
