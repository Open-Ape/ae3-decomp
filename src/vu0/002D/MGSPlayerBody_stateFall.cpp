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
    f32 baseHeight;
    u8 pad73C[4];
    void (*next)(Self *);
};

extern "C" {
extern const char D_006FD990[];
extern Name D_006FE7D0, D_006FE7F0;
extern f32 game_pictureTime;
void MGSPlayerBody_stateStandOrRun(Self *);
void MGSPlayerBody_stateLand(Self *);
s32 MGSPlayerBody_reactToHit(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void Matrix_construct(void *);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
}

static inline f32 GetY(s128 v)
{
    v4si tmp = __builtin_mips5900_prot3w((v4si)v);
    f32 y;
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(tmp));
    return y;
}

/* State of the player: falls without ground below him until he is less than 1 unit above the ground, then lands. */
extern "C" void MGSPlayerBody_stateFall(Self *self)
{
    if (self->timer == 0)
        MGSPlayerBody_playMotion(self, D_006FE7D0, 1.0f, 0);
    self->flags |= 0x20;
    if (!(self->flags & 0x10000000)) {
        self->flags |= 0x10;
        self->timer = 0;
        self->next = MGSPlayerBody_stateStandOrRun;
    }
    s128 m[4];
    Matrix_construct(m);
    Matrix_00277E6C tmp = Puppet_markMatrixByName(self, Name(D_006FE7F0));
    m[0] = tmp.r[0];
    m[1] = tmp.r[1];
    m[2] = tmp.r[2];
    m[3] = tmp.r[3];
    if (GetY(m[3]) - self->baseHeight < 1.0f) {
        self->flags |= 0x10;
        self->timer = 0;
        self->next = MGSPlayerBody_stateLand;
    }
}
