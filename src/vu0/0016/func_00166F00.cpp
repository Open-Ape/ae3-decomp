#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline f32 GetX(v4si v)
{
    f32 f;
    /* matching device: extract the low word into a general register */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 GetXu(v4si v)
{
    s32 i;
    /* matching device: extract the low word into a general register */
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
typedef float v4sf __attribute__((vector_size(16)));
struct Curve;
extern "C" {
f32 func_0049DAC0(Curve *c, f32 t, f32 base, f32 scale);
f32 func_0044C39C(v4sf v);
f32 func_0044C3A8(v4sf v);
f32 func_0044C3B8(v4sf v);
f32 func_0049E974(v4si v);
v4si func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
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

static inline v4si WithW(v4si v, f32 w)
{
    v4si zw;
    /* matching device: reserve t6 during packing so the state load uses t5 */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v) : "$14");
    return (v4si)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(zw), (v2di)v);
}
struct State {
    u8 pad[0x36C];
    u8 local;
};
struct Target {
    s32 index;
    State *state;
    v4sf r0, r1, r2, r3;
};
static inline u128 Transform(Target *m, u128 a)
{
    v4sf v = (v4sf)a;
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, m->r0, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m->r1, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m->r2, v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m->r3, v, 8, o);
    return (u128)o;
}

struct Obj {
    u8 pad[0x60];
    v4sf scale;
    u8 gap[0x40];
    Tween position;
};

extern "C" u128 func_00166F00(Obj *self, Target *target, f32 u)
{
    Tween *tw = &self->position;
    f32 x = self->position.curves[0].Eval(u, GetX(self->position.from), func_0044C39C((v4sf)self->position.delta));
    f32 dy = func_0044C3A8((v4sf)tw->delta);
    f32 y = func_0049DAC0(&tw->curves[1], u, GetY(tw->from), dy);
    f32 dz = func_0044C3B8((v4sf)tw->delta);
    f32 z = func_0049DAC0(&tw->curves[2], u, GetZ(tw->from), dz);
    f32 dw = func_0049E974(tw->delta);
    f32 w = func_0049DAC0(&tw->curves[3], u, GetW(tw->from), dw);
    v4si r[1];
    r[0] = func_0044BD3C(x, y, z, w);

    v4si v = WithW(r[0], 0.0f);
    State *state = target->state;
    /* matching device: keep the flag in t5 across the branch */
    register u32 local asm("$13");
    local = state->local;
    if (local)
        v = (v4si)Transform(target, (u128)v);
    else
        v = (v4si)__builtin_mips5900_vmul(15, self->scale, (v4sf)v, (v4sf)v);
    return (u128)v;
}
