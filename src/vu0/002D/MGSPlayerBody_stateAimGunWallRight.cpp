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
    u8 pad122[0xEE];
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
    u8 pad6F8[0x24];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
};


extern "C" {
extern const char D_006FD990[];
extern Name D_006FDB40, D_006FDB60;
extern f32 game_pictureTime;
void MGSPlayerBody_stateFireGunWallRight(Self *);
void MGSPlayerBody_stateLowerGunWallRight(Self *);
s32 MGSPlayerBody_reactToHit(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void Matrix_construct(void *);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

/* State of the player: aims the banana gun after stepping out to the right of a wall; letting the stick go quickly
 * fires, slowly leads back. */
extern "C" void MGSPlayerBody_stateAimGunWallRight(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FDB40, 1.0f, 0);
        self->timer += game_pictureTime;
        if (Dot(self->v220, self->v340) > 0)
            self->v220 = __builtin_mips5900_vmulf(15, self->v220, -1.0f, self->v220);
        sound_playAt(Name(D_006FD990), self->q210, 64, 64, 0, 0, 0, 1.0f);
    } else {
        self->b121 = true;
    }
    self->flags |= 0x8A6;
    if (!MGSPlayerBody_reactToHit(self)) {
        if (self->timer > game_pictureTime && self->phase <= 0.1f) {
            if (self->timer < game_pictureTime * 20.0f) {
                s128 m[4];
                Matrix_construct(m);
                Matrix_00277E6C tmp = Puppet_markMatrixByName(self, Name(D_006FDB60));
                self->flags |= 0x410;
                m[0] = tmp.r[0];
                m[1] = tmp.r[1];
                m[2] = tmp.r[2];
                m[3] = tmp.r[3];
                self->pos = m[3];
                self->axis = m[2];
                self->next = MGSPlayerBody_stateFireGunWallRight;
            } else {
                self->b121 = false;
                self->flags |= 0x10;
                self->next = MGSPlayerBody_stateLowerGunWallRight;
            }
            self->timer = 0;
        } else if (self->phase <= 0.9f) {
            self->timer += game_pictureTime;
        } else {
            self->timer = game_pictureTime;
        }
    }
}
