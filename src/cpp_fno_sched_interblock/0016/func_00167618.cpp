/* matching device: -fno-sched-interblock to reproduce register allocation and scheduling */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

/* matching device: pack both pairs of float lanes */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: form the low pair from scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the upper pair independently. */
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
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
}
struct Curve {
    f32 (*evaluate)(f32);
    bool reverse, invert;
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

extern "C" void func_00167618(Object *self, Matrix *out, f32 t)
{
    Curve *curve = self->curve;
    f32 base = self->base;
    f32 scale = self->scale;
    if (curve->reverse)
        t = 1.0f - t;
    f32 result = curve->evaluate(t);
    if (curve->invert) {
        /* matching device: preserve the result register across the optional inversion */
        register f32 temp asm("$f1") = result;
        /* matching device: keep the input in f1. */
        asm("" : "+f"(temp));
        /* matching device: let the subtraction write a separate result register. */
        asm("sub.s %0,%1,%2" : "=f"(result) : "f"(1.0f), "f"(temp));
    }

    f32 angle = (base + scale * result) * 3.14159274f * 2.0f;
    angle -= truncFloat(angle / 6.28318548f) * 6.28318548f;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f);
    u128 r1 = func_0044BD3C(-s, c, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    out->r[0].q = r0;
    out->r[1].q = r1;
    out->r[2].q = r2;
    out->r[3].q = r3;
}
