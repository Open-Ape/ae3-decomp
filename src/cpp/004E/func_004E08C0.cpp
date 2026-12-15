#include "common.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Obj {
    Name n0;
    Name n20;
    Name n40;
    s32 i60;
    f32 f64;
    bool b68;
    f32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
};

extern "C" void func_004E08C0(Obj *self)
{
    self->f70 = 1.0f;
    self->n0 = Name();
    self->n40 = Name();
    self->f78 = 1.0f;
    self->f7C = 1.0f;
    self->f64 = 8.0f;
    self->i60 = 3;
    self->n20 = Name();
    self->f6C = 0.1f;
    self->f74 = 0.99f;
    self->b68 = false;
}
