#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    u8 pad20[0xA0];
    s32 iC0;
    f32 fC4;
    bool bC8;
    u8 padC9[0x7];
    Name nD0;
    Name nF0;
    f32 f110;
    f32 f114;
    s32 i118;
    u8 pad11C[0x4];
    Name n120;
};

/* Start values for the settings of a car on a path: speed 1, 3 hit points, no monkey car. */
extern "C" void CarEntitySettings_construct(Obj *self)
{
    self->iC0 = 0;
    self->bC8 = false;
    self->fC4 = 1.0f;
    self->f110 = 1.0f;
    self->f114 = 1.0f;
    self->i118 = 3;
    self->n0 = Name();
    self->nF0 = Name();
    self->n120 = Name();
    self->nD0 = Name();
}
