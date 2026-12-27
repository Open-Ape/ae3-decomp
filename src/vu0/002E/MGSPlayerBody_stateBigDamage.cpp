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
    u8 pad748[8];
    f32 factor;
};

extern "C" {
void MGSPlayerBody_stateStandOrRun(Actor *);
extern f32 game_pictureTime;
extern Name D_006FF6D0;
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32) throw();
}

/* Player state: is knocked back by a heavy hit, slowing down over 60 frames; then he can walk again and cannot be hit
 * for another 64 frames. */
extern "C" void MGSPlayerBody_stateBigDamage(Actor *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FF6D0, 1.5f, 0);
        self->duration -= game_pictureTime;
    }
    self->flags |= 0x20;
    self->timer += game_pictureTime;
    if (self->timer < game_pictureTime * 60.0f) {
        f32 t = 1.0f - self->timer / (game_pictureTime * 60.0f);
        Vec impulse = __builtin_mips5900_vmulf(15, self->impulse, 2.0f, self->impulse);
        impulse = __builtin_mips5900_vmulf(15, impulse, t, impulse);
        impulse = __builtin_mips5900_vmulf(15, impulse, t, impulse);
        self->position = __builtin_mips5900_vadd(15, self->position, impulse, self->position);
    }
    if (self->timer >= self->duration) {
        self->next = MGSPlayerBody_stateStandOrRun;
        self->timer = 0;
        self->flags = (self->flags | 0x10) & ~0x200000;
        self->delay = game_pictureTime * 64.0f;
    }
}
