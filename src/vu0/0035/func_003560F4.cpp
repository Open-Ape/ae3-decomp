#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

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

typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

register v4sf vz asm("vf0");

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Obj {
    f32 f0;
    f32 f4;
    u8 pad8[8];
    u128 v10;
    u128 v20;
    u128 v30;
    f32 f40;
    f32 f44;
    u8 pad48[4];
    f32 f4C;
    f32 f50;
    f32 f54;
    u8 pad58[0xF8 - 0x58];
    f32 fF8;
};

extern "C" {
u128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0044C3A8(u128);
f32 func_00359E48(u128);
void func_003560F4(Obj *self, const Matrix *mat);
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

static inline v4sf Forward(const Matrix &m)
{
    v4sf p, t;
    p = __builtin_mips5900_vsub(11, vz, vz, p);
    p = __builtin_mips5900_vaddbc(4, vz, vz, 8, p);
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

static inline v4sf TransformPoint(const Matrix &m, v4sf p)
{
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), vz, 8, t);
}

static inline v4sf Rotate(const Matrix &m, v4sf p)
{
    v4sf t;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
}

void func_003560F4(Obj *self, const Matrix *mat)
{
    f32 zero = 0;
    u128 w = Q(TransformPoint(*mat, F(SetY(self->v10, self->f4C))));
    self->f4 = zero;
    self->f0 = zero;
    u128 q = SetY(w, zero);
    self->v10 = q;
    self->v30 = q;
    self->v20 = q;
    f32 y = func_0044C3A8(w);
    self->f4C = y;
    self->f54 = y;
    self->f50 = y;
    self->f44 = zero;
    self->f40 = zero;
    Matrix m = RotY(self->fF8);
    self->fF8 = func_00359E48(Q(Rotate(*mat, Forward(m))));
}
