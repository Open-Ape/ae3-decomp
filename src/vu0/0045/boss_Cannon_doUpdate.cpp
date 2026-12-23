#include "common.h"

struct Component {
    u128 *value;
    s32 axis;
};

struct boss_Cannon {
    u8 pad0[0x58];
    s32 state;
    u8 pad5C[0x94];
    u128 v;
    u8 pad100[0x24];
    u8 f124[0x1D0];
    f32 f2F4;
};

extern "C" {
void func_00457008(boss_Cannon *);
u128 func_0044BD80(u128, s32, f32);
void func_0010A86C(void *);
}

#define SET(c, f) do { f32 f_ = (f); u128 *p_ = (c).value; *p_ = func_0044BD80(*p_, (c).axis, f_); } while (0)

extern "C" void boss_Cannon_doUpdate(boss_Cannon *self)
{
    Component c;

    if (self->state == 1) {
        func_00457008(self);
    }
    c.value = &self->v;
    c.axis = 1;
    SET(c, self->f2F4);
    func_0010A86C(self->f124);
}
