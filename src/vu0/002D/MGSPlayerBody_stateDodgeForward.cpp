#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: VU constant vector */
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
    v4si axis, pos;
    u8 pad300[0x40];
    v4sf v340;
    u8 pad350[16];
    v4sf q360;
    u8 pad370[0x358];
    s64 serial;
    u8 pad6D0[4];
    f32 f6D4;
    f32 phase;
    u8 pad6DC[0x18];
    s32 flags;
    u8 pad6F8[8];
    s32 s700;
    u8 pad704[0x18];
    f32 timer;
    u8 pad720[0xC];
    f32 duration, f730, weight;
    u8 pad738[8];
    void (*next)(Self *);
#ifndef VERSION_SCPS_15096
    u8 pad744[12];
    f32 scale;
#endif
};

static inline v4si SetW(v4si v, f32 w)
{
    v4si tmp;
    /* matching device: ppacw lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (v4si)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

static inline v4sf MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: ppacw lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    /* matching device: ppacw lane pack */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw(zw, xy);
}

static inline v4sf Scale(v4sf v, f32 t)
{
    return __builtin_mips5900_vmulf(15, v, t, v);
}

extern "C" {
extern const char D_006FE720[];
extern Name D_006FE700;
extern s64 D_006A2F28;
extern f32 game_pictureTime;
void MGSPlayerBody_stateStandOrRun(Self *);
f32 MGSPlayerBody_playMotion(Self *, Name, f32, f32) throw();
s32 sound_playAt(const Name &, s128, s32, s32, s32, s32, s32, f32);
}

static inline s64 NextSerial()
{
    return D_006A2F28++;
}

/* State of the player: darts forward out of the way when a jump button is pressed; his body also hits others during
 * the first 24 frames. */
extern "C" void MGSPlayerBody_stateDodgeForward(Self *self)
{
    if (self->timer == 0) {
        self->duration = MGSPlayerBody_playMotion(self, D_006FE700, 1.0f, 0);
        self->duration -= game_pictureTime;
#ifdef VERSION_SCPS_15096
        self->f730 = 1.4f;
#else
        self->f730 = self->scale * 1.4f;
#endif
        self->flags |= 0x08000000;
        self->serial = NextSerial();
        sound_playAt(Name(D_006FE720), (s128)self->q210, 64, 64, 0, 0, 0, 1.0f);
    }
    f32 k = (1.0f - self->timer / self->duration) * 2.0f;
    if (k > 0)
        self->v230 = __builtin_mips5900_vadd(15, self->v230, Scale(Scale(self->v220, k), self->f6D4 * 0.5f + 0.5f), self->v230);
    f32 dt = game_pictureTime;
    if (self->timer < dt * 24.0f) {
        v4sf v = __builtin_mips5900_vadd(15, MakeVec4(0, 5.0f, 0, 0), Scale(self->v220, 5.0f), v);
        v = __builtin_mips5900_vadd(15, (v4sf)self->q210, v, v);
        self->flags |= 0x400;
        self->axis = SetW((v4si)v, 20.0f);
        self->pos = SetW((v4si)v, 4.0f);
    }
    self->timer += dt;
    self->s700 = 0x22;
    self->flags |= 0x20020;
    if (self->timer >= self->duration) {
        self->timer = 0;
        self->flags |= 0x10;
        self->flags &= ~0x08000000;
        self->s700 = 0xE;
        self->next = MGSPlayerBody_stateStandOrRun;
    }
}
