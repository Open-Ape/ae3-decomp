#include "common.h"

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Actor {
    u8 pad[0x210];
    s128 pos;
    u8 pad220[0x4D4];
    int flags;
    u8 pad6F8[8];
    int mode;
    u8 pad704[0x18];
    f32 timer, velocity;
    u8 pad724[8];
    f32 duration, speed;
    u8 pad734[12];
    void (*next)(Actor *);
    f32 height;
};

extern "C" {
extern f32 D_00635488;
extern Name D_006FF720;
void func_00208260(int);
void func_002E29C4(Actor *);
f32 func_0054F6A4(Actor *, Name, f32, f32) throw();
}

extern "C" void func_002E28F4(Actor *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FF720, 1.0f, 0);
        self->duration -= D_00635488;
    }
    func_00208260(0);
    self->flags |= 0x320;
    self->timer += D_00635488;
    self->mode = 15;
    if (self->timer >= self->duration) {
        self->flags |= 0x10;
        self->timer = 0;
        self->next = func_002E29C4;
    }
}
