#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct State {
    u8 pad[0x6F4];
    s32 flags;
    u8 pad6F8[8];
    s32 action;
    u8 pad704[0x14];
    u8 active;
    f32 timer;
    u8 pad720[12];
    f32 duration;
    int pad730;
    f32 ratio;
    u8 pad738[8];
    void (*next)(State *);
};

extern "C" {
extern f32 D_00635488;
extern Name D_006FD920;
f32 func_0054F6A4(State *, Name, f32, f32) throw();
int func_002E1E20(State *);
void func_002D9CA8(State *);
}

extern "C" void func_002D9B94(State *self)
{
    if (self->timer == 0.0f) {
        self->duration = func_0054F6A4(self, D_006FD920, 1.0f, 0.0f);
        self->duration -= D_00635488;
    }
    self->timer += D_00635488;
    self->flags |= 0x20;
    if (func_002E1E20(self))
        return;
    self->ratio = self->timer / self->duration;
    if (self->flags & 0x800000)
        self->flags |= 0x1008;
    else
        self->flags |= 0x84;
    if (self->duration <= self->timer) {
        self->timer = 0.0f;
        self->next = func_002D9CA8;
        self->flags |= 0x10;
        self->ratio = 1.0f;
    }
}
