#include "common.h"

typedef int v4si_390A54 __attribute__((vector_size(16)));
static inline v4si_390A54 Vec4_390A54(f32 x, f32 y, f32 z, f32 w)
{
    v4si_390A54 xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern v4si_390A54 wipe_scale;
extern v4si_390A54 wipe_offset;

void wipe_setAreaOffset(f32);
f32 expf(f32);
f32 fastSin(f32);

void wipe_moveStraight(f32 t)
{
    wipe_setAreaOffset(t);
    wipe_scale = Vec4_390A54(1.0f, 1.0f, expf(t * 8.0f) * 0.03f, 0.0f);
    wipe_offset = Vec4_390A54(0.0f, fastSin(t * 6.2831855f) * -0.5f, 0.0f, 0.0f);
}
