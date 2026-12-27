#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    Name n20;
    bool b40;
    bool b41;
    bool b42;
    u8 pad43;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    u8 pad5C[4];
    Name n60;
    f32 f80;
    f32 f84;
};

/* Start values for the settings of a camera that may move along some axes only: all axes free, blends of one second. */
extern "C" void LimitCameraEntitySettings_construct(Obj *self)
{
    f32 zero = 0;
    self->b42 = true; //M
    self->b41 = true; //M
    self->f4C = zero; //M
    self->f48 = zero; //M
    self->f44 = zero; //M
    self->f58 = zero; //M
    self->f54 = zero; //M
    self->f84 = 1.0f; //M
    self->f80 = 1.0f; //M
    self->f50 = zero; //M
    self->n20 = Name(); //F
    self->n0 = Name(); //F
    self->n60 = Name(); //F
    self->b40 = true; //M
}
