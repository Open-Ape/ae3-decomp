#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern v4si wipe_offset;
extern v4si wipe_rotation;
extern v4si wipe_scale;
void wipe_setAreaOffset(f32);
f32 expf(f32);
f32 fastSin(f32);

void wipe_moveTurning(f32 x)
{
    wipe_setAreaOffset(x);
    wipe_scale = Vec4(1.0f, 1.0f, expf(x * 8.0f) * 0.03f, 0.0f);
    wipe_rotation = Vec4(0.0f, 0.0f, (x * 2.5f + 0.75f) * 3.1415927f, 0.0f);
    wipe_offset = Vec4(0.0f, fastSin(x * 6.2831855f) * -0.5f, 0.0f, 0.0f);
}
