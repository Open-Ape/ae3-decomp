#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Actor {
    u8 pad[0x6D0];
    f32 delay;
    u8 extra[0x20];
    s32 flags;
    u8 gap[0x24];
    f32 timer;
    u8 data[0xC];
    f32 duration;
    u8 tail[0x10];
    void (*next)(Actor *);
};

extern "C" {
extern f32 D_00635488;
extern Name D_006FF6A0;
f32 func_0054F6A4(Actor *, Name, f32, f32) throw();
void func_002E0E2C(Actor *);

void func_002E262C(Actor *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FF6A0, 1.0f, 0);
        self->duration -= D_00635488;
    }
    self->flags |= 0x4321;
    self->timer += D_00635488;
    if (self->timer >= self->duration) {
        self->next = func_002E0E2C;
        self->timer = 0;
        self->flags = (self->flags | 0x10) & ~0x200000;
        self->delay = D_00635488 * 64.0f;
    }
}
}
