#include "common.h"
typedef int v4si __attribute__((mode(V4SI)));
typedef float v4sf __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct Matrix { v4sf m[8]; };
struct Curve {
    Matrix basis;
    v4sf output[2];
    Matrix *coeff;
    f32 t;
    s32 flags;
};

static inline v4sf transform(const Matrix &m, v4sf v)
{
    v4sf x = __builtin_mips5900_vmulbc(15, m.m[4], v, 1, x);
    x = __builtin_mips5900_vmaddbc(15, x, m.m[5], v, 2, x);
    x = __builtin_mips5900_vmaddbc(15, x, m.m[6], v, 4, x);
    return __builtin_mips5900_vmaddbc(15, x, m.m[7], v, 8, x);
}

extern "C" v4sf func_0036F8C8(Curve *p)
{
    f32 t = p->t;
    f32 square = t * t;
    v4sf powers = (v4sf)Vec4(square * t, square, t, 1.0f);
    v4sf value = transform(p->basis, transform(*p->coeff, powers));
    p->flags |= 2;
    p->output[1] = value;
    return value;
}
