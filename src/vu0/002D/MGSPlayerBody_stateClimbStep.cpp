#include "common.h"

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
    v4si q210;
    v4sf v220, v230;
    u8 pad240[0xA0];
    s128 axis, pos;
    u8 pad300[0x40];
    v4sf v340;
    u8 pad350[16];
    v4sf q360;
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


typedef long long v2di __attribute__((vector_size(16)));
static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

static inline v4sf normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}


static inline v4sf Scale(v4sf v, f32 t)
{
    return __builtin_mips5900_vmulf(15, v, t, v);
}

static inline v4sf Blend(v4sf a, v4sf b, f32 t)
{
    v4sf x = Scale(a, 1.0f - t);
    return __builtin_mips5900_vadd(15, x, Scale(b, t), x);
}

static inline v4sf Neg(v4sf a)
{
    v4sf zero = __builtin_mips5900_vsub(15, vz, vz, zero);
    return __builtin_mips5900_vsub(15, zero, a, zero);
}

static inline v4sf Offset(Self *self)
{
    return __builtin_mips5900_vsub(15, self->q360, Scale(self->v340, 2.0f), self->q360);
}

extern "C" {
extern Name D_006FE790;
extern f32 game_pictureTime;
void MGSPlayerBody_stateStandOrRun(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
}

/* State of the player: turns to the step in front of him and climbs on top of it. */
extern "C" void MGSPlayerBody_stateClimbStep(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FE790, 1.0f, 0) - game_pictureTime;
        self->flags |= 0x8000;
    }
    self->flags |= 0x320;
    self->timer += game_pictureTime;
    if (self->timer > game_pictureTime && self->timer <= game_pictureTime * 16.0f) {
        f32 t = (self->timer - game_pictureTime) / (game_pictureTime * 15.0f);
        v4sf target = Neg(self->v340);
        self->v220 = normalized(Blend(self->v220, target, t));
        self->q210 = SetW((v4si)Blend((v4sf)self->q210, self->q360, t), 1.0f);
    }
    if (self->timer > game_pictureTime * 24.0f && self->timer <= game_pictureTime * 31.0f) {
        f32 t = (self->timer - game_pictureTime * 24.0f) / (game_pictureTime * 7.0f);
        self->q210 = SetW((v4si)Blend((v4sf)self->q210, Offset(self), t), 1.0f);
    }
    if (self->timer >= self->duration) {
        self->flags |= 0x10;
        self->timer = 0;
        self->next = MGSPlayerBody_stateStandOrRun;
        self->v220 = Neg(self->v340);
        self->q210 = SetW((v4si)Offset(self), 1.0f);
    }
}
