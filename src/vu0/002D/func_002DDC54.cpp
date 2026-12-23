#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

/* The class of src/vu0_nzd/002D/movement_states.cpp, with its member names. */
struct Self {
    u8 pad0[0x6D4];
    f32 speed;
    u8 pad6D8[0x1C];
    s32 flags;
    u8 pad6F8[0x24];
    f32 timer;
    u8 pad720[0xC];
    f32 duration;
    u8 pad730[16];
    void (*next)(Self *);
    u8 pad744[12];
#ifndef VERSION_SCPS_15096
    f32 scale;   /* not in the Japanese version: what follows is 4 bytes lower there */
#endif
    u8 pad754[4];
#ifndef VERSION_SCPS_15096
    bool active; /* not in the Japanese version */
#endif
    s32 pad75C[7];
    s32 state;
};

extern "C" {
extern f32 D_00635488;
s32 func_002DD4F0(Self *);
void func_002DD880(Self *);
extern Name D_007416C0[];
struct MTState;
extern MTState D_00698E48;
u32 func_0036F444(MTState *);
f32 func_0054F6A4(Self *, const Name &, f32, f32);
s32 func_002EB150();
void func_002DDD94(Self *);
}

extern "C" void func_002DDC54(Self *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_007416C0[(func_0036F444(&D_00698E48) >> 7) & 3], 1.0f, 0);
        self->duration -= D_00635488;
    }
    if (!func_002DD4F0(self)) {
        self->flags |= 0x20;
        self->timer += D_00635488;
        if (self->state != func_002EB150() && func_002EB150() == 1) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = func_002DDD94;
        } else if (self->timer >= self->duration || self->speed > 0 || (self->flags & 0x800000)) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = func_002DD880;
        }
    }
}
