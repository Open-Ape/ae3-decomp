#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    u8 pad20[0xD0];
    Name nF0;
    Name n110;
    s32 i130;
    bool b134;
    bool b135;
    s32 i138;
    Name n140;
    bool b160;
    Name n170;
    Name n190;
    bool b1B0;
    u8 pad1B1[0x2F];
    bool b1E0;
    bool b1E1;
};

/* Start values for the settings of a switch button: empty names, all options off. */
extern "C" void ButtonEntitySettings_construct(Obj *self)
{
    self->i130 = 0;
    self->b134 = false;
    self->b135 = false;
    self->i138 = 0;
    self->b160 = false;
    self->b1B0 = false;
    self->b1E0 = false;
    self->n0 = Name();
    self->n110 = Name();
    self->nF0 = Name();
    self->n140 = Name();
    self->n190 = Name();
    self->n170 = Name();
    self->b1E1 = false;
}
