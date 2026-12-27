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
extern Name D_006FDA30;
extern f32 game_pictureTime;
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32);
s32 MGSPlayerBody_reactToHit(Self *);
void MGSPlayerBody_stateAimGunCrawling(Self *);
}

/* State of the player: raises the banana gun while lying on the ground, then goes on to aiming. */
extern "C" void MGSPlayerBody_stateRaiseGunCrawling(Self *self)
{
    if (self->time == 0.0f) {
        self->limit = MGSPlayerBody_playMotion(self, D_006FDA30, 1.0f, 0.0f);
        self->limit -= game_pictureTime;
    }
    self->state = 7;
    self->flags |= 0x20;
    if (MGSPlayerBody_reactToHit(self))
        return;
    self->time += game_pictureTime;
    if (self->flags & 0x01800000)
        self->flags |= 0x1008;
    if (self->limit <= self->time) {
        self->next = MGSPlayerBody_stateAimGunCrawling;
        self->time = 0.0f;
        self->flags |= 0x10;
    }
}
