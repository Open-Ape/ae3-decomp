#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &other) { q[0] = other.q[0]; q[1] = other.q[1]; }
};

struct Actor {
    u8 pad[0x210];
    s128 pos;
    u8 pad220[0x10];
    Vec position;
    u8 pad240[0x100];
    Vec direction;
    u8 pad350[0x70];
    Vec impulse;
    u8 pad3D0[0x300];
    f32 delay, phase;
    u8 pad6D8[0x1C];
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
#ifndef VERSION_SCPS_15096
    u8 pad748[8];
    f32 factor;
#endif
};

extern "C" {
void func_002DD880(Actor *);
int func_002E1E20(Actor *);
extern f32 D_00635488;
extern char D_006FEE80[];
extern Name D_006FF0C0;
int func_0036252C(const Name &, s128, int, int, int, int, int, f32);
f32 func_0054F6A4(Actor *, Name, f32, f32) throw();
}

extern "C" void func_002E0AC4(Actor *self)
{
    if (self->timer == 0) {
        self->duration = func_0054F6A4(self, D_006FF0C0, 1.0f, 0);
        self->duration -= D_00635488;
        func_0036252C(Name(D_006FEE80), self->pos, 64, 64, 0, 0, 0, 1.0f);
    }
    self->flags |= 0x20;
    self->timer += D_00635488;
    if (!func_002E1E20(self)) {
#ifdef VERSION_SCPS_15096
        if (self->timer > D_00635488 * 8.0f && self->phase > 0) {
            self->next = func_002DD880;
            self->timer = 0;
            self->flags |= 0x10;
        }
#endif
        Vec delta = __builtin_mips5900_vmulf(15, self->direction, 0.3f, self->direction);
#ifndef VERSION_SCPS_15096
        delta = __builtin_mips5900_vmulf(15, delta, self->factor, delta);
#endif
        self->position = __builtin_mips5900_vadd(15, self->position, delta, self->position);
        if (self->timer >= self->duration) {
            self->next = func_002DD880;
            self->timer = 0;
            self->flags |= 0x10;
        }
    }
}
