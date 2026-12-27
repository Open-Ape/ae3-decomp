#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

extern "C" void EntityTransform_construct(void *) throw();

struct Obj {
    bool b0;
    Name n10;
    Name n30;
    Name n50;
    Name n70;
    Name n90;
    u8 b0pad[0x70];
    u8 m120[0x70];
    u8 m190[0x70];
    u8 m200[0x70];
    u8 m270[0x70];
};

/* Start values for one of the four parts of the settings of a range camera: on, empty names, five empty transforms. */
extern "C" void RangeCameraEntityPart_construct(Obj *self)
{
    EntityTransform_construct((u8 *)self + 0xB0);
    EntityTransform_construct(self->m120);
    EntityTransform_construct(self->m190);
    EntityTransform_construct(self->m200);
    EntityTransform_construct(self->m270);
    self->b0 = true;
    self->n90 = Name();
    self->n70 = Name();
    self->n50 = Name();
    self->n30 = Name();
    self->n10 = Name();
}
