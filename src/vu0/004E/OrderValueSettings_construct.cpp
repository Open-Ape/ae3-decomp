#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    u8 pad0[0x20];
    Name n20;
    Name n40;
    v4sf v60;
    v4sf v70;
    Name n80;
    s32 iA0;
    Name nB0;
    Name nD0;
    Name nF0;
    s8 b110;
};

register v4sf vz asm("vf0");

/* Start values for the order that changes a value of an object: empty names, zero arguments, all bits of the mask set. */
extern "C" void OrderValueSettings_construct(Obj *self)
{
    v4sf w = vz;
    self->b110 = -1;
    self->v70 = w;
    self->v60 = w;
    self->n20 = Name();
    self->n40 = Name();
    self->nD0 = Name();
    self->nF0 = Name();
    self->nB0 = Name();
    self->n80 = Name();
    self->iA0 = 0;
}
