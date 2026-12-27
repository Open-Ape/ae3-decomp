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
extern Name D_006FF410, D_006FF430;
void Puppet_setRate(void *, u32, f32);
void MGSPlayerBody_stateBoxSitDown(Actor *);
int MGSPlayerBody_reactToHit(Actor *);
extern f32 game_pictureTime;
extern Name D_006FF3F0;
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32) throw();
}

/* Player state: walks or runs hidden under the box; sits down again as soon as the stick is released. */
extern "C" void MGSPlayerBody_stateBoxWalk(Actor *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FF3F0, 1.0f, 0);
        self->duration -= game_pictureTime;
        self->timer += game_pictureTime;
    }
    self->flags |= 0x2000;
    if (!MGSPlayerBody_reactToHit(self)) {
        if (self->phase > 0.8f) {
            MGSPlayerBody_playMotion(self, D_006FF410, 1.0f, 0);
            self->mode = 22;
        } else if (self->phase > 0) {
            MGSPlayerBody_playMotion(self, D_006FF430, 1.0f, 0);
            Puppet_setRate(self, 0, self->phase * 1.5f);
            self->mode = 17;
        } else {
            self->next = MGSPlayerBody_stateBoxSitDown;
            self->timer = 0;
            self->flags |= 0x10;
        }
    }
}
