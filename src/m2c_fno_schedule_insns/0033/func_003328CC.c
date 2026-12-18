#include "common.h"
#include "m2c_macros.h"

void func_00332B90(void *);
void func_0033C35C(void *, s32);
extern f32 D_0070DFE0;
extern f32 D_0070DFE8;

/* matching device: -fno-schedule-insns keeps the flag setup ahead of the branch. */
void func_003328CC(void *self, s32 mode)
{
    f32 *value;
    /* matching device: keep the original mode in t7 while preparing the call's second argument. */
    register s32 flag asm("t7") = mode;
    register s32 one asm("a1") = 1;
    u8 active = M2C_FIELD(self, u8 *, 0x74);
    /* matching device: mask the mode in the delay slot after loading the flag. */
    __asm__("" : "+r"(flag) : "r"(active));
    s32 enabled = flag & 0xFF;
    if (active) {
        func_0033C35C(self, one);
        if (enabled) {
            M2C_FIELD(self, f32 *, 0x78) = -0.5f;
            value = &D_0070DFE0;
        } else {
            M2C_FIELD(self, s8 *, 0x75) = 0;
            M2C_FIELD(self, f32 *, 0x78) = 1.3f;
            value = &D_0070DFE8;
        }
        M2C_FIELD(self, f32 *, 0x7C) = *value;
        func_00332B90(M2C_FIELD(self, void **, 4));
    }
}
