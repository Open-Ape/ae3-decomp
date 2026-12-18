#include "common.h"
#include "m2c_macros.h"

void func_0020C0F8(f32, f32, f32, f32);
void func_0032F1B0(void *, f32, f32);

void func_0032F11C(void *self) {
    s32 remaining;

    if (M2C_FIELD(M2C_FIELD(self, void **, 0x58), u8 *, 0x45) == 0) {
        M2C_FIELD(self, s32 *, 0x354) = 4;
    } else {
        remaining = M2C_FIELD(self, s32 *, 0x3A0) - 1;
        M2C_FIELD(self, s32 *, 0x3A0) = remaining;
        if (remaining == 0) {
            func_0020C0F8(0.3f, 2.0f, 0.4f, 0.0f);
            return;
        }
        if (remaining <= 0) {
            func_0032F1B0(self, 0.92f, 1.0f);
        }
    }
}
