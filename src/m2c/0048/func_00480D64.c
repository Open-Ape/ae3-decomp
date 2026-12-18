#include "common.h"
#include "m2c_macros.h"

/* The state at 0x60 selects the reset path. Both paths update the timer at 0x6C. */
void func_00104470(void *, s32);
void func_0010CD14(void **);
void func_0010CD9C(void *);
void func_0010D080(void *, s128);
void func_0020AF68(void *);
void func_0027651C(void *, s32);
extern f32 D_006C1028;
extern f32 D_006C102C;

void func_00480D64(void *self)
{
    f32 *duration;
    s32 state = -1;

    if (!M2C_FIELD(self, u8 *, 0x78) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f))
        state = M2C_FIELD(self, s32 *, 0x60);

    switch (state) {
    case 1:
        func_0027651C(M2C_FIELD(self, void **, 0xE0), 0);
        func_0027651C(M2C_FIELD(self, void **, 0x124), 0);
        M2C_FIELD(M2C_FIELD(self, void **, 0xE0), s32 *, 0xA4) = 0;
        M2C_FIELD(M2C_FIELD(self, void **, 0x124), s32 *, 0xA4) = 0;
        func_00104470(self, 1);
        duration = &D_006C102C;
set_timer:
        M2C_FIELD(self, f32 *, 0x6C) = *duration;
        return;
    case 0:
        if (M2C_FIELD(self, u8 *, 0x130) == 1) {
            func_0027651C(M2C_FIELD(self, void **, 0xE0), 0);
            func_0027651C(M2C_FIELD(self, void **, 0x124), 0);
            M2C_FIELD(M2C_FIELD(self, void **, 0xE0), s32 *, 0xA4) = 0;
            M2C_FIELD(M2C_FIELD(self, void **, 0x124), s32 *, 0xA4) = 0;
        } else {
            void *part = self + 0x3E0;
            func_0010CD14(part);
            func_0010D080(part, M2C_FIELD(self, s128 *, 0xF0));
        }
        func_0010CD9C(self + 0x140);
        func_0010CD9C(self + 0x220);
        func_0010CD9C(self + 0x300);
        func_00104470(self, 1);
        duration = &D_006C1028;
        goto set_timer;
    case 2:
        func_0020AF68(self);
        return;
    }
}
