#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xCE];
    char name[32];
    u128 q210;
    v4sf v220, v230;
    u8 pad240[0x100];
    v4sf v340, v350;
    u128 q360;
    u8 pad370[0x320];
    v4si input;
    u8 pad6A0[0x34];
    f32 speed;
    u8 pad6D8[0x1C];
    s32 flags;
    u8 pad6F8[16];
    s32 selected;
    u8 pad70C[16];
    f32 timer, elapsed, countdown;
    u8 pad728[4];
    f32 duration, f730, weight, height, f73C;
    void (*next)(Self *);
    u8 pad744[12];
    f32 scale;
    u8 pad754[4];
    bool active;
};

extern "C" {
extern f32 game_pictureTime;
extern const char D_006FE9B0[];
extern Name D_006FEEB0;
extern Name D_006FEED0;
extern Name D_006FEEF0;
extern Name D_006FEF10;
extern Name D_006FEF30;
extern Name D_006FEF50;
extern const char D_006FEF70[];
extern const char D_006FEF88[];
void mgsCamera_endView(Name, s32);
void MGSPlayerBody_stateWallLookLeft(Self *);
s32 MGSPlayerBody_reactToHit(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
int strcmp(const char *, const char *);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: lane extract */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline v4sf UnitZ()
{
    v4sf v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

/* Player state: leans out to the left at the end of a wall, for 18 frames; the motion depends on whether a weapon is
 * selected. */
extern "C" void MGSPlayerBody_stateWallLookLeftStart(Self *self)
{
    if (self->timer == 0) {
        self->f73C = 0;
        if (self->selected)
            self->duration = MGSPlayerBody_playMotion(self, D_006FEEB0, 1.0f, 0);
        else
            self->duration = MGSPlayerBody_playMotion(self, D_006FEED0, 1.0f, 0);
        self->duration -= game_pictureTime;
        sound_playAt(Name(D_006FE9B0), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    if (!strcmp(self->name, D_006FEF70) && !self->selected)
        MGSPlayerBody_playMotion(self, D_006FEEF0, 1.0f, self->timer);
    else if (!strcmp(self->name, D_006FEF88) && self->selected)
        MGSPlayerBody_playMotion(self, D_006FEF10, 1.0f, self->timer);
    self->flags |= 0x23;
    if (MGSPlayerBody_reactToHit(self)) {
        if (Dot(self->v220, UnitZ()) > 0.1f)
            mgsCamera_endView(D_006FEF30, 0);
        else
            mgsCamera_endView(D_006FEF50, 2);
    } else {
        self->f73C = self->timer / (game_pictureTime * 18.0f);
        self->timer += game_pictureTime;
        if (self->timer > game_pictureTime * 18.0f) {
            self->flags |= 0x10;
            self->timer = 0;
            self->next = MGSPlayerBody_stateWallLookLeft;
        }
    }
}
