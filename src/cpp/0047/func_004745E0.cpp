#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pair the scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* matching device: a one-instruction maximum; the compiler does not move the pointer step across it. */
static inline f32 maximum(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* Eight spots on a circle around the origin. */
struct Point {
    s128 q;
    Point() {}
};

extern "C" {
s32 func_00112CC4();
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_001062DC(s128);

s128 func_004745E0()
{
    Point points[8];
    f32 farthest = 0.0f;
    s32 best = 0;
    if (func_00112CC4() == 2)
        return pack(0.0f, 0.0f, 110.0f, 0.0f);
    f32 radius = 90.0f;
    f32 step = 0.7853982f;
    s32 i;
    Point *point;
    /* matching device: an empty use, so best is set up before the loop counter. */
    asm("" : : "r"(best));
    for (i = 0, point = points; i < 8; ++i) {
        f32 angle = step * i;
        f32 x = func_0036DA14(angle) * radius;
        f32 z = func_0036DBF4(angle) * radius;
        point->q = pack(x, 0.0f, z, 0.0f);
        f32 distance = func_001062DC(point->q);
        ++point;
        farthest = maximum(farthest, distance);
        if (farthest == distance)
            best = i;
        /* matching device: a second use of i, which decides the order of the saved registers. */
        asm("" : : "r"(i));
    }
    return points[best].q;
}
}
