#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

extern "C" void EntityTransform_construct(void *) throw();

struct Obj {
    u8 base[0x70];
    Name n70;
    Name n90;
    Name nB0;
    Name nD0;
    u8 padF0[0x20];
    s32 i110;
    u8 pad114[0xC];
    Name n120;
};

/* Start values for the settings of an object to bump into: no transform, empty names. */
extern "C" void CollidableEntitySettings_construct(Obj *self)
{
    EntityTransform_construct(self);
    self->nD0 = Name();
    self->n90 = Name();
    self->n70 = Name();
    self->nB0 = Name();
    self->n120 = Name();
    self->i110 = 0;
}
