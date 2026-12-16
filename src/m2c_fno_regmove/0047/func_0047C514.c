/* matching device: -fno-regmove preserves instruction order and register allocation. */
#include "common.h"
#include "m2c_macros.h"
s32 func_001058DC();
s32 func_00105914();
s32 func_00106668();
s128 func_00108830();
extern M2C_UNK D_006C0BC8;
extern M2C_UNK D_006C0BD0;
extern M2C_UNK D_006C0BD8;

s32 func_0047C514(void *self) {
    /* matching device: pin state to its original register. */
    register s32 state asm("t5");

    if (M2C_FIELD(self, u8 *, 0x1D8) != 0) {
        state = 3;
        if (M2C_FIELD(self, f32 *, 0x348) < M2C_FIELD(self, f32 *, 0x1F0)) {
            M2C_FIELD(self, f32 *, 0x1F0) = 0.0f;
        } else {
            s32 result = func_001058DC(&D_006C0BC8);

            state = 0xD;
            if (result != 1) {
                state = func_00105914(&D_006C0BD0, func_00106668(M2C_FIELD(self, s128 *, 0xF0), func_00108830(), 0)) + 1;
            }
        }
    } else {
        state = 0xC;
        if (M2C_FIELD(self, s32 *, 0x58) == 0xD) {
            state = (func_00105914(&D_006C0BD8, func_00106668(M2C_FIELD(self, s128 *, 0xF0), func_00108830(), 0)) != 0) ? 5 : 4;
        }
    }
    /* matching device: keep the surrounding instructions in order. */
    __asm__ volatile("" ::: "memory");
    return state;
}
