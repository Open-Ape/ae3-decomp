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
    u8 pad0[0x11D];
    bool held;
    u8 pad11E[3];
    bool b121;
    u8 pad122[0xEE];
    u128 q210;
    v4sf v220, v230;
    u8 pad240[0xA0];
    s128 axis, pos;
    u8 pad300[0x40];
    v4sf v340;
    u8 pad350[16];
    u128 q360;
    v4sf up;
    u8 pad380[0x358];
    f32 phase;
    s32 buttons, state;
    u8 pad6E4[0x10];
    s32 flags;
    u8 pad6F8[8];
    s32 mode;
    u8 pad704[0x18];
    f32 timer;
    f32 elapsed;
    u8 pad724[8];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
};

extern "C" {
extern const char D_006FE380[];
extern Name D_006FE360;
extern f32 game_pictureTime;
void MGSPlayerBody_stateLayBomb(Self *);
void MGSPlayerBody_stateLowerGunWallRight(Self *);
s32 MGSPlayerBody_reactToHit(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void Matrix_construct(void *);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
}

/* State of the player: bends down with a watermelon bomb and holds it until the right stick is let go. */
extern "C" void MGSPlayerBody_stateReadyBomb(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FE360, 2.0f, 0);
        self->duration -= game_pictureTime;
        self->elapsed = 0;
        sound_playAt(Name(D_006FE380), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    self->flags |= 0x40000;
    if (self->flags & 0x800000)
        self->flags |= 0x1008;
    if (!MGSPlayerBody_reactToHit(self)) {
        if (self->timer > game_pictureTime * 15.5f) {
            if (self->phase <= 0.0f) {
                self->flags |= 0x10;
                self->timer = 0;
                self->next = MGSPlayerBody_stateLayBomb;
                self->held = false;
                return;
            }
            self->held = true;
            self->timer -= game_pictureTime;
        }
        self->elapsed += game_pictureTime;
        self->timer += game_pictureTime;
    }
}
