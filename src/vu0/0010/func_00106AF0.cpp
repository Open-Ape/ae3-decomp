/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for this instruction order. */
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
    /* matching device: pack the two float bit patterns as EE words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the two float bit patterns as EE words. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

/* matching device: read the constant VU0 vector for the reciprocal square root. */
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

extern f32 D_00635488;

extern "C" {
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_00106E84(u128, u128);
u128 func_00106AF0(u128 v, u128 arg1, f32 a);
}

/* The signs of the sine and cosine terms suggest a rotation about Y. */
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

static inline v4sf Apply(const Matrix &m, v4sf p)
{
    v4sf t = p;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), p, 8, t);
}

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

u128 func_00106AF0(u128 v, u128 arg1, f32 a)
{
    /* matching device: keep both factors in saved floating-point registers. */
    register f32 step asm("$f20") = a;
    register f32 dt asm("$f21") = D_00635488;
    /* matching device: keep the load before the call. */
    asm("" : "+f"(dt));
    f32 d = func_00106E84(v, arg1);
    /* matching device: retain the scale register across the call. */
    asm("" : "+f"(dt));
    step *= dt;
    f32 t = __builtin_fabsf(d) <? step;
    if (d > 0.0f) {
        Matrix m = RotY(t);
        v = Q(Apply(m, F(v)));
    } else {
        Matrix m = RotY(-t);
        v = Q(Apply(m, F(v)));
    }
    return Q(Normalized(F(v)));
}
