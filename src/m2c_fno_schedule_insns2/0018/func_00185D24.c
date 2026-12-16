/* matching device: -fno-schedule-insns2 for instruction scheduling and register allocation. */
#include "common.h"

static inline f32 DivS(f32 a, f32 b)
{
    f32 r;
    /* matching device: issue the two delay slots before division. */
    __asm__("nop\n\tnop\n\tdiv.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 SqrtS(f32 a)
{
    f32 r;
    /* matching device: issue the two delay slots before the square root. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(a));
    return r;
}

typedef struct { f32 f0; f32 f4; f32 f8; f32 fC; f32 f10; } T;

void func_00185D24(T *o, f32 a, f32 b, f32 c) {
    f32 r, m;
    /* matching device: keep the initial field stores after the zero tests. */
    __asm__ volatile("" ::: "memory");
    if (a == 0.0f || b == 0.0f || c == 0.0f) {
        return;
    }
    o->f0 = a;
    o->f8 = c;
    r = DivS(b, c);
    m = b * r;
    if (a < m) {
        f32 d = SqrtS(DivS(a, m));
        o->f10 = r * d;
        o->fC = r * d;
        /* matching device: constrain the lifetime of o. */
        __asm__("" : "+r"(o) :  : "memory");
        o->f4 = b * d;
    } else {
        o->f4 = b;
        o->fC = r;
        o->f10 = r + DivS(a - m, b);
    }
}
