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
    Name nE0;
    Name n100;
    Name n120;
    f32 f140;
};

/* Start values for the settings of a bridge that falls down: empty names, it shakes for 2 seconds. */
extern "C" void DropableEntitySettings_construct(Obj *self)
{
    self->n0 = Name(); //F
    self->n120 = Name(); //F
    self->n100 = Name(); //F
    self->nE0 = Name(); //F
    self->nC0 = Name(); //F
    self->nA0 = Name(); //F
    self->n80 = Name(); //F
    self->n60 = Name(); //F
    self->n40 = Name(); //F
    self->n20 = Name(); //F
    self->f140 = 2.0f; //M
}
