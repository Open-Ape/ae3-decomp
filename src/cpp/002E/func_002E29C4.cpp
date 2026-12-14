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
extern char D_006FF700[];
extern Name D_006FF750;
void func_00208260(int);
void func_002E29C4(Actor *);
int func_0036252C(const Name &, s128, int, int, int, int, int, f32);
f32 func_0054F6A4(Actor *, Name, f32, f32) throw();
}

extern "C" void func_002E29C4(Actor *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FF750, 1.0f, 0);
        self->duration -= D_00635488;
        func_0036252C(Name(D_006FF700), self->pos, 64, 64, 0, 0, 0, 1.0f);
    }
    self->flags |= 0x320;
    self->timer += D_00635488;
    self->mode = 15;
    func_00208260(0);
}
