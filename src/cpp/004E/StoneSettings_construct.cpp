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
    s32 i80;
    f32 f84;
    f32 f88;
    u8 pad8C[4];
    Name n90;
    Name nB0;
    Name nD0;
};

/* Start values for the settings of a stone on a path: starts at altitude 50, size of its cube 12.25. */
extern "C" void StoneSettings_construct(Obj *self)
{
    self->f84 = 50.0f; //M
    self->f88 = 12.25f; //M
    self->n60 = Name(); //F
    self->n40 = Name(); //F
    self->n20 = Name(); //F
    self->n0 = Name(); //F
    self->nD0 = Name(); //F
    self->nB0 = Name(); //F
    self->i80 = 0; //M
    self->n90 = Name(); //F
}
