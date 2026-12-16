#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: pack both pairs of float lanes */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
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

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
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

struct Target {
    u128 (**vtable)(Target *);
};
struct Object {
    u8 pad[0x8C];
    Target *target;
    u8 pad90[0x240];
    f32 angle;
};

extern "C" u128 func_0031E088(Object *self)
{
    u128 out;
    if (self->target) {
        Matrix m = RotY(self->angle);
        v4sf v = F(self->target->vtable[3](self->target));
        v4sf t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), v, 1, t);
        t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), v, 2, t);
        t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), v, 4, t);
        out = Q(__builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), v, 8, t));
    } else {
        out = 0;
    }
    return out;
}
