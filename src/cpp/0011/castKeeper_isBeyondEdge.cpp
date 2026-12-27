/* Tells on which side of the line from a to b the point c lies, seen from above. */
#include "common.h"

typedef long long Pair __attribute__((vector_size(16)));

struct Point;

/* A reference to one lane of a point. */
struct Lane {
    Point *const point;
    const s32 index;

    Lane(Point *p, s32 i) : point(p), index(i) {}
    operator f32() const;
    void set(f32 value) const;
    void operator=(f32 value) const;
};

struct Point {
    u128 q;

    Lane operator[](s32 i) { return Lane(this, i); }
};

extern "C" u128 simd_Vector_with(u128, s32, f32);

inline Lane::operator f32() const
{
    u128 shifted;
    f32 value;
    /* matching device: shift the requested word down after the three EE delay slots. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(point->q));
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
    return value;
}

inline void Lane::operator=(f32 value) const { point->q = simd_Vector_with(point->q, index, value); }

/* The first lane update is expanded in place; the others call the shared copy. */
inline void Lane::set(f32 value) const
{
    u128 mask = 0xFFFFFFFF;
    Pair word;
    /* matching device: take just the low word of the float. */
    asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and the mask into the selected lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
        : "+r"(word), "+r"(mask) : "r"(16 - index * 4));
    Pair keep = __builtin_mips5900_pnor((Pair)mask, (Pair)(u128)0);
    point->q = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)point->q, keep), word);
}

extern "C" s32 castKeeper_isBeyondEdge(Point a, Point b, Point c)
{
    Point ab, ac;

    ab[0].set(b[0] - a[0]);
    ab[2] = b[2] - a[2];
    ac[0] = c[0] - a[0];
    ac[2] = c[2] - a[2];
    return ab[0] * ac[2] - ab[2] * ac[0] > 0.0f;
}
