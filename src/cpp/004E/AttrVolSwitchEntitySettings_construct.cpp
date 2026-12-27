#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    s32 i20;
    u8 pad24[0x2C];
    Name n50;
    u8 pad70[0x20];
    Name n90;
    u8 padB0[0x40];
    Name nF0;
    Name n110;
    Name n130;
    Name n150;
    bool b170;
    u8 pad171[0xF];
    Name n180;
    f32 f1A0;
};

/* Start values for the settings of a volume that changes its height: empty names, 2 seconds from one box to the next. */
extern "C" void AttrVolSwitchEntitySettings_construct(Obj *self)
{
    self->n0 = Name();
    self->n180 = Name();
    self->n150 = Name();
    self->n130 = Name();
    self->n110 = Name();
    self->nF0 = Name();
    self->n50 = Name();
    self->n90 = Name();
    self->i20 = 0;
    self->b170 = false;
    self->f1A0 = 2.0f;
}
