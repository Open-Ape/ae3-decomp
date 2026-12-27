#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Actor {
    u8 pad0[0x121];
    u8 active;
    u8 pad122[0x230-0x122];
    Vec position;
    u8 pad240[0x100];
    Vec direction;
    u8 pad350[0x6F4-0x350];
    int flags;
    u8 pad6F8[0x71C-0x6F8];
    f32 time;
    u8 pad720[12];
    f32 duration;
    int pad730;
    f32 progress;
    int pad738[2];
    void (*next)(Actor *);
};

extern "C" {
extern f32 game_pictureTime;
extern Name D_006FDB10;
f32 MGSPlayerBody_playMotion(Actor *, Name, f32, f32);
int MGSPlayerBody_reactToHit(Actor *);
void MGSPlayerBody_stateAimGunWallRight(Actor *);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

/* State of the player: steps out to the right from behind a wall and raises the banana gun. */
extern "C" void MGSPlayerBody_stateRaiseGunWallRight(Actor *self)
{
    if (self->time == 0.0f) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FDB10, 1.0f, 0.0f);
        self->duration -= game_pictureTime;
    }
    self->flags |= 0x122;
    if (!MGSPlayerBody_reactToHit(self)) {
        f32 duration = self->duration;
        self->time += game_pictureTime;
        self->progress = self->time / duration;
        if (game_pictureTime * 8.0f <= self->time && self->time < game_pictureTime * 24.0f) {
            Vec a = normalized(self->direction);
            Vec up;
            up = __builtin_mips5900_vsub(13, vz, vz, up);
            up = __builtin_mips5900_vaddbc(2, vz, vz, 8, up);
            Vec side = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, up), up, a);
            side = __builtin_mips5900_vmulf(15, side, 10.f, side);
            side = __builtin_mips5900_vmulf(15, side, 0.0625f, side);
            self->position = __builtin_mips5900_vsub(15, self->position, side, self->position);
        }
        if (duration <= self->time) {
            self->time = 0;
            self->active = 0;
            self->progress = 1.0f;
            self->flags |= 0x10;
            self->next = MGSPlayerBody_stateAimGunWallRight;
        }
    }
}
