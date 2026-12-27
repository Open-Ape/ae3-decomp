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
extern const char D_006FE580[];
extern Name D_006FE560;
extern f32 game_pictureTime;
void MGSPlayerBody_stateCrawl(Self *);
void MGSPlayerBody_stateBoxSitDown(Self *);
extern s32 D_00693A4C;
s32 MGSPlayerBody_reactToHit(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
void Matrix_construct(void *);
Matrix_00277E6C Puppet_markMatrixByName(void *, const Name &);
}

static inline v4sf UnitZ()
{
    v4sf v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

/* State of the player: lies down when the crouch button is pressed while he hardly moves, then goes on to crawling. */
extern "C" void MGSPlayerBody_stateLieDown(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FE560, 1.0f, 0);
        self->duration -= game_pictureTime;
        self->flags |= 0x400000;
        self->mode = 7;
        self->up = UnitZ();
        sound_playAt(Name(D_006FE580), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    s32 flag = D_00693A4C & 1;
    if (flag && (self->state & 0x1000) && (self->buttons & 0x8000)) {
        self->flags &= ~0x400000;
        self->flags |= 0x10;
        self->timer = 0;
        self->next = MGSPlayerBody_stateBoxSitDown;
        return;
    }
    self->timer += game_pictureTime;
    self->flags |= 0x20;
    if (!MGSPlayerBody_reactToHit(self) && self->timer >= self->duration) {
        self->flags |= 0x10;
        self->timer = 0;
        self->next = MGSPlayerBody_stateCrawl;
        self->up = UnitZ();
    }
}
