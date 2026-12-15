#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (u128)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Pair {
    f32 v[2];
    Pair(f32 a, f32 b) { v[0] = a; v[1] = b; }
};

struct Body {
    u8 pad0[0x280];
    Matrix m;
};

struct Obj {
    u8 pad0[4];
    Body *body;
};

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
u128 func_0032DDF4(Obj *self, s32 side, f32 dist);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline v4sf Apply4(u128 a, u128 b, u128 c, u128 d, v4sf p)
{
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, F(a), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(b), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(c), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(d), p, 8, t);
}

static inline v4sf Apply(const Matrix &m, v4sf p)
{
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

u128 func_0032DDF4(Obj *self, s32 side, f32 dist)
{
    Pair angles = ({ Pair t(-0.785398066f, 0.785398066f); t; });
    Body *body = self->body;
    f32 d = dist * 18.0f;
    Matrix m = RotY(angles.v[side]);
    v4sf v = Apply(m, F(MakeVec4(0.0f, 0.0f, d, 1.0f)));
    v = Apply4(body->m.r[0].q, body->m.r[1].q, body->m.r[2].q, body->m.r[3].q, v);
    return SetW(Q(v), 1.0f);
}
