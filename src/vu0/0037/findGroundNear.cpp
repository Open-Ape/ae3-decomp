/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
    Vec4 withW(f32 w) const
    {
        Words t;
        /* matching device: replace the last lane with a packed word interleave. */
        asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(q));
        t = __builtin_mips5900_prot3w(t);
        return Vec4((u128)__builtin_mips5900_pcpyld((Pair)t, (Pair)q));
    }
};

static inline Vec4 operator+(Vec4 a, Vec4 b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

/* Filled in by a line test. */
struct Hit {
    Vec4 point;
    u8 pad10[0x1C];
    u8 hit;
};

extern "C" {
void drawDebugLine(u128, u128, u128);
void LineHit_construct(Hit *, u128, u128, s32, s32, s32);
}

/* Finds the ground within ten units above or below a point. */
extern "C" s32 findGroundNear(Vec4 pos, Vec4 *ground)
{
    Vec4 p = pos.withW(1.0f);
    Vec4 high = (p + Vec4(0.0f, 10.0f, 0.0f, 0.0f)).withW(1.0f);
    Vec4 low = (p + Vec4(0.0f, -10.0f, 0.0f, 0.0f)).withW(1.0f);
    drawDebugLine(high.q, low.q, Vec4(1.0f, 0.0f, 0.0f, 1.0f).q);
    Hit hit;
    LineHit_construct(&hit, high.q, low.q, 0, 0, 0);
    if (hit.hit) {
        *ground = hit.point;
        return 1;
    }
    *ground = Vec4((u128)unit);
    return 0;
}
