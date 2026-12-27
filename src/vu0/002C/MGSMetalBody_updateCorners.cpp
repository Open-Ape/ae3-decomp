/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "common.h"

/* Moves the four points that are still in motion along Y. A point that falls to the ground is held just above it and
   its speed is reversed and reduced; it stops once the speed is small. The points, their speeds and the mask are the
   ones MGSMetalBody_pushCorners sets. Field names are inferred. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

struct Vec4 {
    u128 q;

    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack each pair of scalar components in a general register. */
        __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
    }

    f32 Y() const
    {
        f32 f;
        u128 rotated = (u128)__builtin_mips5900_prot3w((v4si)q);
        /* matching device: read the low word as a scalar. */
        __asm__("sll %0,%1,0" : "=r"(f) : "r"(rotated));
        return f;
    }

    void SetY(f32 y)
    {
        u128 xy;
        /* matching device: interleave the new Y with the old X. */
        __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(q));
        u128 high = (u128)__builtin_mips5900_pcpyud((v2di)q, (v2di)q);
        q = (u128)__builtin_mips5900_pcpyld((v2di)high, (v2di)xy);
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline f32 Fabs(f32 x)
{
    f32 r;
    /* matching device: the asm form keeps the speed store ahead of the absolute value. */
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

struct Self {
    u8 pad0[0x40];
    Vec4 points[4];
    f32 speeds[4];
    u8 pad90[0x200];
    s32 moving;
};

/* Lets corners that were pushed up fall and bounce in every frame until they are still, so that the robot's body rocks. */
extern "C" void MGSMetalBody_updateCorners(Self *self)
{
    Vec4 *point = self->points;
    f32 *rate = self->speeds;

    for (s32 i = 0; i < 4; ++i, ++point, ++rate) {
        bool still = !((self->moving >> i) & 1);
        if (still)
            continue;

        f32 speed = *rate;
        Vec4 next = *point + Vec4(0, speed, 0, 0);
        if (next.Y() < 0.01f) {
            next.SetY(0.011f);
            *point = next;
            *rate = speed * -0.4f;
            if (Fabs(*rate) < 0.6f)
                self->moving &= ~(1 << i);
        } else {
            *point = next;
            *rate = (speed - 0.6f) * 0.9f;
        }
    }
}
