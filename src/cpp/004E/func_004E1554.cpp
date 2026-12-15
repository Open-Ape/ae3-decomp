#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    Name n20;
    Name n40;
    Name n60;
    Name n80;
    Name nA0;
    Name nC0;
    f32 fE0;
};

extern "C" void func_004E1554(Obj *self)
{
    self->n40 = Name();
    self->n20 = Name();
    self->n0 = Name();
    self->n80 = Name();
    self->n60 = Name();
    self->nA0 = Name();
    self->nC0 = Name();
    self->fE0 = 1.0f;
}
