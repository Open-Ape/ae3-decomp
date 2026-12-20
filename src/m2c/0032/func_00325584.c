#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635484;
extern u8 D_00698E48[];
f32 func_0036F548(void *, f32, f32);
void func_00168968(f32, f32, f32);
s32 func_00343800(void *);
void func_00168838(f32, f32);

void func_00325584(void *self, u8 enable)
{
    if (enable) {
        void *owner = M2C_FIELD(self, void **, 0x20);

        f32 x = func_0036F548(D_00698E48, 0.4f, 0.6f);
        f32 y = func_0036F548(D_00698E48, 5.0f, 15.0f);
        f32 z = func_0036F548(D_00698E48, -10.0f, -20.0f);
        func_00168968(x, y, z);

        if (func_00343800(owner)) {
            M2C_FIELD(owner, s32 *, 0x828) = 2;
            M2C_FIELD(owner, s32 *, 0x824) = 2;
            M2C_FIELD(owner, s32 *, 0x820) = (s32)(D_00635484 * 1.5f);
        } else {
            M2C_FIELD(owner, s32 *, 0x828) = 3;
            M2C_FIELD(owner, s32 *, 0x824) = 3;
            M2C_FIELD(owner, s32 *, 0x820) = (s32)(D_00635484 * 2.5f);
        }
        func_00168838(1.5f, 0.4f);
        M2C_FIELD(owner, u8 *, 0x47B) = 1;
    }
}
