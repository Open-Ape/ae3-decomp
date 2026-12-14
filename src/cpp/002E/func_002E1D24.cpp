#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Self {
    u8 pad[0x6F4];
    u32 flags;
    u8 pad6F8[8];
    s32 state;
    u8 pad704[0x18];
    f32 time;
    u8 pad720[0xC];
    f32 limit;
    u8 pad730[0x10];
    void (*next)(Self *);
};

extern "C" {
extern Name D_006FF4F0;
extern f32 D_00635488;
f32 func_0054F6A4(Self *, Name, f32, f32);
s32 func_002E1E20(Self *);
void func_002DD880(Self *);
}

extern "C" void func_002E1D24(Self *self)
{
    if (self->time == 0.0f) {
        self->limit = func_0054F6A4(self, D_006FF4F0, 3.0f, 0.0f);
        self->limit -= D_00635488;
    }
    self->state = 14;
    if (self->flags & 0x800000)
        self->flags |= 0x20;
    if (func_002E1E20(self))
        return;
    self->time += D_00635488;
    self->flags |= 0x40;
    if (self->limit <= self->time) {
        self->next = func_002DD880;
        self->time = 0.0f;
        self->flags |= 0x10;
        self->flags &= ~0x08000000;
    }
}
