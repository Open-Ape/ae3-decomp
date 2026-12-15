#include "common.h"

struct Rec {
    s32 id;
    struct { s8 a, b, c; } abc;
    u8 pad7[9];
    u128 q10;
    f32 f20;
    u8 pad24[0xC];
    u128 q30;
    f32 f40;
};

extern "C" Rec *func_005079D0(Rec *self, const Rec *o)
{
    self->abc = o->abc;
    self->q10 = o->q10;
    self->f20 = o->f20;
    self->q30 = o->q30;
    self->f40 = o->f40;
    return self;
}
