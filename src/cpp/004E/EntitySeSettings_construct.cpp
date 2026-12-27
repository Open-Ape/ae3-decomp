#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    Name n20;
    s32 i40;
    u8 pad44[0xC];
    Name n50;
    f32 f70;
    s32 i74;
    bool b78;
    bool b79;
    u8 pad7A[2];
    f32 f7C;
};

/* Start values for a sound that an object plays when a value passes a mark: mark 0.5, both directions, 2D only. */
extern "C" void EntitySeSettings_construct(Obj *self)
{
    self->i40 = 0;
    self->i74 = 0;
    self->f70 = 0.5f;
    self->f7C = -1.0f;
    self->b78 = true;
    self->n0 = Name();
    self->n20 = Name();
    self->n50 = Name();
    self->b79 = false;
}
