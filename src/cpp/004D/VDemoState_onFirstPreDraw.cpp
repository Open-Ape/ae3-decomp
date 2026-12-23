#include "common.h"

struct Name {
    u128 v[2];
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
};

extern "C" {
extern Name D_006DFF80;
s32 func_00362178(const Name &);
}

struct Owner {
    u8 pad0[0x3A2];
    bool b3A2;
    u8 pad3A3[0xA9];
    s32 i44C;
    s32 pad450;
    s32 i454;
};

struct VDemoState {
    u8 pad0[0x14];
    Owner *owner;
};

extern "C" void VDemoState_onFirstPreDraw(VDemoState *self)
{
    Owner *o = self->owner;
    if (o->b3A2) {
        o->i44C = 1;
        Name tmp(D_006DFF80);
        o->i454 = func_00362178(tmp);
    }
}
