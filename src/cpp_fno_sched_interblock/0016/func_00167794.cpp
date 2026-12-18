/* matching device: -fno-sched-interblock keeps the callback and inversion blocks separate. */
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack both pairs of float lanes */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}

/* The callback and two flag bytes suggest a curve with independent input and output reversal. */
struct Curve {
    f32 (*evaluate)(f32);
    u8 reverse, invert;
};
struct Object {
    u8 pad[0x104];
    f32 base, scale;
    Curve *curve;
};

/* matching device: keep the truncation in the FPU */
static inline f32 truncFloat(f32 x)
{
    __asm__("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(x) : "f"(x));
    return x;
}

extern "C" void func_00167794(Object *self, Matrix *out, f32 t)
{
    Curve *curve = self->curve;
    f32 base = self->base;
    f32 scale = self->scale;
    if (curve->reverse)
        t = 1.0f - t;
    t = curve->evaluate(t);
    f32 original = t;

    /* matching device: keep the original curve result live in f1 across the inversion. */
    while (0) {}
    /* matching device: use f0 for the result of either path. */
    register f32 value asm("$f0") = t;
    if (curve->invert) {
        value = 1.0f - original;
    }

    f32 angle = (base + scale * value) * 3.14159274f * 2.0f;
    angle -= truncFloat(angle / 6.28318548f) * 6.28318548f;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    out->r[0].q = r0;
    out->r[1].q = r1;
    out->r[2].q = r2;
    out->r[3].q = r3;
}
