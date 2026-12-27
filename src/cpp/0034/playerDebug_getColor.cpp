/* Returns one of nine debug colours. The table is filled on the first call. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline s128 pack(f32 x, f32 y)
{
    s128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline s128 color(f32 r, f32 g, f32 b, f32 a)
{
    s128 lo = pack(r, g);
    s128 hi = pack(b, a);
    Words all = __builtin_mips5900_ppacw((Words)hi, (Words)lo);
    return (s128)all;
}

extern "C" {
extern s8 D_00742028;
extern s128 D_00742030[9];

s128 playerDebug_getColor(s32 index)
{
    if (!D_00742028) {
        D_00742028 = 1;
        s128 *colors = D_00742030;
        colors[0] = color(1.0f, 1.0f, 1.0f, 1.0f);
        colors[1] = color(1.0f, 0.2f, 0.1f, 0.8f);
        colors[2] = color(1.0f, 0.9f, 0.3f, 0.7f);
        colors[3] = color(0.3f, 0.3f, 0.9f, 0.5f);
        colors[4] = color(0.1f, 0.7f, 0.3f, 0.5f);
        colors[5] = color(0.6f, 0.3f, 0.8f, 0.5f);
        colors[6] = color(1.0f, 0.5f, 1.0f, 1.0f);
        colors[7] = color(0.2f, 0.9f, 1.0f, 1.0f);
        colors[8] = color(1.0f, 1.0f, 1.0f, 1.0f);
    }
    return D_00742030[index];
}
}
