// wipe_moveLateSpin: per-frame sky/light update (mode 3 of wipe_drawFrame; same shape as wipe_moveTurning/wipe_moveSwinging).
// wipe_scale = (1, 1, sin(a*8)*0.03, 0); if t > 0.5: wipe_rotation = (1, 1, u*21.99, 0) and
// wipe_offset = (g(u*11.31)*0.3, g(u*10.68)*0.3, 0, 0) with u = t - 0.5.
// Vec4b packs xy into a temporary, copies it out (xy = v) and then reuses the temporary for zw. Because the
// temporary is overwritten after the copy, copy propagation cannot fold the copy away, which gives retail's
// "ppacw t7,s0,s0; por t5,zero,t7" (the (1,1) half is shared with the wipe_rotation store through t5).
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

static inline v4si Vec4b(f32 x, f32 y, f32 z, f32 w)
{
    v4si v, xy;
    __asm__("ppacw %0,%1,%2" : "=r"(v) : "r"(y), "r"(x));
    xy = v;
    __asm__("ppacw %0,%1,%2" : "=r"(v) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(v, xy);
}

extern v4si wipe_offset;
extern v4si wipe_rotation;
extern v4si wipe_scale;
void wipe_setAreaOffset(f32);
f32 fastCos(f32);
f32 fastSin(f32);
f32 expf(f32);

void wipe_moveLateSpin(f32 t)
{
    f32 a;
    f32 amp;
    f32 x;

    wipe_setAreaOffset(t);
    a = t * 0.1f;
    if (t < 0.5f) {
        a += (1.0f - fastCos(t * 6.2831855f)) * 0.25f;
    } else {
        a += 0.9f - fastCos((t - 0.5f) * 3.1415927f) * 0.4f;
    }
    wipe_scale = Vec4b(1.0f, 1.0f, expf(a * 8.0f) * 0.03f, 0.0f);
    if (0.5f < t) {
        f32 u = t - 0.5f;
        amp = 0.3f;
        wipe_rotation = Vec4b(1.0f, 1.0f, u * 21.991148f, 0.0f);
        x = fastSin(u * 11.309733f) * amp;
        u *= 10.681416f;
        wipe_offset = Vec4(x, fastSin(u) * amp, 0.0f, 0.0f);
    }
}
