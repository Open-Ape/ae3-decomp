#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
/* matching device: VU constant vector */
register v4sf vz asm("vf0");

struct Name {
    s128 q[2];
    Name(const char *) throw();
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(Name)); }
    explicit Name(const Name *src) {
        /* matching device: hold both halves of this name across the timer store */
        register s128 x asm("t7") = src->q[0];
        register s128 y asm("t6") = src->q[1];
        asm("" : "+r"(x), "+r"(y));
        q[0] = x; q[1] = y;
    }
};

struct Self {
    u8 pad0[0x121];
    bool b121;
    u8 pad122[0xCE];
    char name[32];
    v4si q210;
    v4sf v220, v230;
    u8 pad240[0x100];
    v4sf v340, v350;
    v4si q360;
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
extern Name D_006FE9D0;
extern Name D_006FE9F0;
extern Name D_006FEA10, D_006FEA30, D_006FEA50, D_006FEA70;
extern const char D_006FE9B0[];
void mgsPlayer_clearCamera(Self *, Name);
void mgsCamera_startView(Name, s32);
void mgsCamera_endView(Name, s32);
s32 MGSPlayerBody_reactToHit(Self *);
void MGSPlayerBody_easeToTarget(Self *, f32);
void MGSPlayerBody_stateWallSidle(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, v4si, s32, s32, s32, s32, s32, f32);
}

static inline f32 Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: extract the dot product from the low word */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(d));
    return x;
}

static inline v4sf UnitZ()
{
    v4sf v = __builtin_mips5900_vsub(11, vz, vz, v);
    return __builtin_mips5900_vaddbc(4, vz, vz, 8, v);
}

typedef long long v2di __attribute__((vector_size(16)));
static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    /* matching device: interleave the replacement W lane */
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

/* Player state: steps back against a wall that is already behind him; ends in the state that sidles along the wall. */
extern "C" void MGSPlayerBody_stateWallStartBackwards(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FE9D0, 1.0f, 0) - game_pictureTime;
        mgsPlayer_clearCamera(self, Name(&D_006FE9F0));
        if (Dot(self->v340, UnitZ()) > 0.1f)
            mgsCamera_startView(D_006FEA10, 0);
        else
            mgsCamera_startView(D_006FEA30, 2);
        /* matching device: keep the saved position in t7 as the name is built */
        register u128 saved asm("t7") = (u128)self->v340;
        self->v350 = (v4sf)saved;
        sound_playAt(Name(D_006FE9B0), self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    self->timer += game_pictureTime;
    self->flags |= 0x121;
    if (MGSPlayerBody_reactToHit(self)) {
        if (Dot(self->v220, UnitZ()) > 0.1f)
            mgsCamera_endView(D_006FEA50, 0);
        else
            mgsCamera_endView(D_006FEA70, 2);
    } else {
        MGSPlayerBody_easeToTarget(self, 1.0f);
        if (self->timer >= self->duration) {
            v4sf d = self->v340;
            self->next = MGSPlayerBody_stateWallSidle;
            self->q210 = SetW(self->q360, 1.0f);
            self->v220 = d;
            self->flags |= 0x10;
            self->timer = 0;
        }
    }
}
