#include "common.h"

struct Matrix_00277E6C {
    s128 r[4];
    Matrix_00277E6C(void *, const void *);
};

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xAE];
    struct Slot { s16 a, b, c; } slots[10];
    u8 pad20C[4];
    u128 q210;
    v4sf v220, v230;
    u8 pad240[0xA0];
    s128 axis, pos;
    u8 pad300[0x40];
    v4sf v340;
    u8 pad350[16];
    u128 q360;
    u8 pad370[0x368];
    f32 phase;
    u8 pad6DC[0x18];
    s32 flags;
    u8 pad6F8[8];
    s32 mode;
    s32 pad704;
    s32 current;
    u8 pad70C[0x10];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
};

extern "C" {
extern const char D_006FD9E0[];
extern Name D_006FDAB0;
extern f32 game_pictureTime;
void MGSPlayerBody_stateAimGunCrawling(Self *);
void MGSPlayerBody_stateLowerGunCrawling(Self *);
s32 MGSPlayerBody_reactToHit(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void Matrix_construct(void *);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
}

static inline bool CanRepeat(Self *self)
{
    Self::Slot *slot = &self->slots[self->current];
    if (slot->b > 0 && slot->a <= 0)
        return false;
    return true;
}

/* State of the player: recoil and reloading after a shot while lying down; aims again if the stick was pushed and
 * there is ammunition. */
extern "C" void MGSPlayerBody_stateFireGunCrawling(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FDAB0, 1.0f, 0) - game_pictureTime;
        self->flags &= ~0x20000000;
    }
    self->mode = 7;
    if (self->timer > game_pictureTime * 20.0f && self->timer <= game_pictureTime * 21.0f)
        sound_playAt(Name(D_006FD9E0), self->q210, 64, 64, 0, 0, 0, 1.0f);
    if (self->flags & 0x1000000)
        self->flags |= 0x40000000;
    self->timer += game_pictureTime;
    self->flags |= 0x20;
    if (self->flags & 0x1800000)
        self->flags |= 0x1008;
    if (self->phase >= 1.0f)
        self->flags |= 0x20000000;
    if (self->timer >= self->duration) {
        if ((self->flags & 0x20000000) &&
            CanRepeat(self)) {
            self->timer = 0;
            self->flags &= ~0x20000000;
            self->flags |= 0x10;
            self->next = MGSPlayerBody_stateAimGunCrawling;
        } else {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = MGSPlayerBody_stateLowerGunCrawling;
        }
    }
}
