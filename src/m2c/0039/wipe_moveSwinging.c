// wipe_moveSwinging: per-frame update of three VU vectors from a phase x (sin/cos-style helpers fastCos /
// fastSin): wipe_scale = (1, 1, f(t*8)*0.03, 0), wipe_rotation = (1, 1, g(x*pi)*6.9115, 0),
// wipe_offset = (g(x*9.5504)*0.2, g(x*9.2991)*0.2, 0, 0). Neighbour of wipe_moveTurning (same globals, same helper).
// The (1.0f, 1.0f) pair is packed from the integer bits of 1.0f: an s32 input lets local-alloc tie the ppacw
// input and output (retail "lui s0,0x3f80; ppacw s0,s0,s0"); an f32 1.0f input is not tied and lands in t7.
#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline v4si Vec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* (1.0f, 1.0f, z, w) */
static inline v4si Vec4One(f32 z, f32 w)
{
    v4si xy, zw;
    s32 one = 0x3F800000; /* 1.0f */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(one), "r"(one));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

extern v4si wipe_offset;
extern v4si wipe_rotation;
extern v4si wipe_scale;
void wipe_setAreaOffset(f32);
f32 expf(f32);
f32 fastSin(f32);
f32 fastCos(f32);

void wipe_moveSwinging(f32 x)
{
    f32 t;

    wipe_setAreaOffset(x);
    t = x * 0.1f;
    if (x < 0.5f) {
        t += (1.0f - fastCos(x * 6.2831855f)) * 0.25f;
    } else {
        t += 0.9f - fastCos((x - 0.5f) * 3.1415927f) * 0.4f;
    }
    wipe_scale = Vec4One(expf(t * 8.0f) * 0.03f, 0.0f);
    wipe_rotation = Vec4One(fastSin(x * 3.1415927f) * 6.9115038f, 0.0f);
    wipe_offset = Vec4(fastSin(x * 9.550442f) * 0.2f, fastSin(x * 9.299114f) * 0.2f, 0.0f, 0.0f);
}
