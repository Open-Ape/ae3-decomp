#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    u8 pad20[0x60];
    Name n80;
    f32 fA0;
    f32 fA4;
    f32 fA8;
};

extern "C" void func_004748D0(Obj *self)
{
    self->fA0 = -1.0f;
    self->n0 = Name();
    self->n80 = Name();
    self->fA4 = 300.0f;
    self->fA8 = 50.0f;
}
