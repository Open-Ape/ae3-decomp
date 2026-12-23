#include "common.h"
#include "m2c_macros.h"
typedef struct { s32 a, b; } StateCopy;
extern const StateCopy D_00709CB0;
void func_00332428(void *, s32);
void func_00344798(void *);
s32 func_00351218(void *);
s32 func_00353B5C(void *);

s32 func_00325B98(u8 *self)
{
    u8 *obj = M2C_FIELD(self, u8 **, 0x20);
    /* matching device: keep the selected mode in t7 across the branch. */
    register s32 mode asm("t7");
    if (M2C_FIELD(self, s32 *, 0x160) == 2) {
        mode = 0x14E0;
        asm("" : "+r"(mode));
    } else {
        mode = 0x14D0;
    }
    M2C_FIELD(obj, s32 *, 0x48C) = mode;
    M2C_FIELD(obj, s32 *, 0x840) = 0x20;
    func_00344798(obj);
    s32 state = M2C_FIELD(self, s32 *, 0x160);
    /* matching device: write the enable word before testing the saved state. */
    register s32 on asm("t7") = 1;
    asm("" : "+r"(on));
    M2C_FIELD(obj, s32 *, 0x8B8) = on;
    asm("" : "+r"(state) : "m"(M2C_FIELD(obj, s32 *, 0x8B8)));
    M2C_FIELD(obj, _Bool *, 0x850) = state == 1;
    func_00353B5C(self + 0x40);
    func_00332428(obj + 0x2E8, 8);
    M2C_FIELD(obj, f32 *, 0x914) = 0.5f;
    M2C_FIELD(*(void **)self, void (**)(void *), 0x14)(self);
    M2C_FIELD(self, StateCopy *, 0x2C) = D_00709CB0;
    return func_00351218(self);
}
