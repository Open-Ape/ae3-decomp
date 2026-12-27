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
    bool b84;
    s32 i88;
    f32 f8C;
    f32 f90;
    f32 f94;
    Name nA0;
};

/* Start values for the settings of a bar to hang on: altitude -15, 30 units wide, speed 0.6. */
extern "C" void HangerEntitySettings_construct(Obj *self)
{
    self->n0 = Name();
    self->b84 = false;
    self->i88 = 0;
    self->f8C = -15.0f;
    self->n40 = Name();
    self->f94 = 0.6f;
    self->f90 = 30.0f;
    self->n20 = Name();
    self->n60 = Name();
    self->nA0 = Name();
    self->i80 = 0;
}
