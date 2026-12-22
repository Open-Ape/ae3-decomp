#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

struct Triangle;
struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(Vec v) : q((u128)v) {}
    operator Vec() const { return (Vec)q; }
    Lane operator[](s32 i) { return Lane(this, i); }
};

extern "C" {
Vec4 func_0021B468(Triangle *);
Vec4 func_0021B854(Triangle *, Vec4, Vec4);
f32 func_004748AC(Vec, Vec);
Vec4 func_0021BAF0(Triangle *, Vec4, Vec4, f32);
}

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the lane is shifted down with the quadword funnel shift after the padding nops. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Vec Sub(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vsub(15, a, b, d);
    return d;
}

static inline Vec Normalize(Vec v)
{
    register Vec unit asm("vf0"); /* matching device: the constant 1.0f lane of the VU0 zero register. */
    Vec d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline f32 Length(Vec v) { return __builtin_sqrtf(func_004748AC(v, v)); }

/* Where the segment from start to end leaves the triangle, pulled in towards the centre by margin.
   A hit on either end of the segment is returned as it is. */
Vec4 func_0021BAF0(Triangle *self, Vec4 start, Vec4 end, f32 margin)
{
    Vec4 hit = func_0021B854(self, start, end);
    s32 moved = 0;
    if ((hit[0] != start[0] || hit[2] != start[2]) && (hit[0] != end[0] || hit[2] != end[2])) moved = 1;
    if ((u8)moved) {
        u128 centre = func_0021B468(self).q;
        Vec direction = Normalize(Sub(hit, func_0021B468(self)));
        u128 from = hit.q;
        u128 to = func_0021B468(self).q;
        f32 distance = Length(Sub((Vec)from, (Vec)to)) - margin;
        Vec step = __builtin_mips5900_vmulf(15, direction, distance, step);
        hit = __builtin_mips5900_vadd(15, (Vec)centre, step, step);
    }
    return hit;
}
