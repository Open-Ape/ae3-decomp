// func_00163C9C: value of a 4-lane tween at time t: each lane is from + delta * curve(t / duration) (t clamped to
// 1, each curve optionally run backwards in time and/or value). A zero duration gives (1, 1, 1, 0).
// func_00163C88 = duration, func_0049DAC0 = out-of-line Curve::Eval, func_0044C39C/C3A8/C3B8/0049E974 = lane getters,
// func_0044BD3C = Vec4(x, y, z, w). Placeholder names.
// The y/z/w lanes of `from` go through an s32 sll result (GetXu) so the value stays in the GPR the lane was in
// (sll t7,t7,0; mtc1 t7,$f13) instead of being reloaded through another GPR; the x lane keeps the f32 form (s3).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline f32 GetX(v4si v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 GetXu(v4si v)
{
    s32 i;
    __asm__("sll %0,%1,0" : "=r"(i) : "r"(v));
    union { s32 i; f32 f; } u;
    u.i = i;
    return u.f;
}
static inline f32 GetY(v4si v)
{
    return GetXu(__builtin_mips5900_prot3w(v));
}
static inline f32 GetZ(v4si v)
{
    return GetXu((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0));
}
static inline f32 GetW(v4si v)
{
    return GetXu(__builtin_mips5900_prot3w((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(__int128_t)0)));
}
static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Curve;
extern "C" {
f32 func_0049DAC0(Curve *c, f32 t, f32 base, f32 scale);
f32 func_0044C39C(v4si v);
f32 func_0044C3A8(v4si v);
f32 func_0044C3B8(v4si v);
f32 func_0049E974(v4si v);
s128 func_0044BD3C(f32, f32, f32, f32);
}

struct Curve {
    f32 (*fn)(f32);
    u8 revT;
    u8 revV;
    f32 Eval(f32 t, f32 base, f32 scale)
    {
        if (revT)
            t = 1.0f - t;
        f32 v = fn(t);
        f32 vv;
        if (revV)
            vv = 1.0f - v;
        else
            vv = v;
        return base + scale * vv;
    }
};

struct Tween {
    v4si from;
    v4si delta;
    Curve *curves;
};

struct Obj163C9C {
    u8 pad0[0xE0];
    Tween tween;
};

extern "C" f32 func_00163C88(Obj163C9C *self);

extern "C" v4si func_00163C9C(Obj163C9C *self, f32 t)
{
    Tween *tw = &self->tween;
    f32 d = func_00163C88(self);
    if (d == 0.0f)
        return Vec4(1.0f, 1.0f, 1.0f, 0.0f);
    f32 u = t / d <? 1.0f;
    f32 x = self->tween.curves[0].Eval(u, GetX(self->tween.from), func_0044C39C(self->tween.delta));
    f32 dy = func_0044C3A8(tw->delta);
    f32 y = func_0049DAC0(&tw->curves[1], u, GetY(tw->from), dy);
    f32 dz = func_0044C3B8(tw->delta);
    f32 z = func_0049DAC0(&tw->curves[2], u, GetZ(tw->from), dz);
    f32 dw = func_0049E974(tw->delta);
    f32 w = func_0049DAC0(&tw->curves[3], u, GetW(tw->from), dw);
    v4si r[1];
    r[0] = (v4si)func_0044BD3C(x, y, z, w);
    return r[0];
}
