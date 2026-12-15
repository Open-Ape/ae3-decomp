#include "common.h"

struct Rec {
    s32 head[4];
    struct { u128 q[6]; } body;
    u8 b0, b1, b2, b3, b4;
};

extern "C" Rec *func_0049FCB0(Rec *self, const Rec *o)
{
    self->body = o->body;
    self->b0 = o->b0;
    self->b1 = o->b1;
    self->b2 = o->b2;
    self->b3 = o->b3;
    self->b4 = o->b4;
    return self;
}
