#include "common.h"
/* matching device: -mvu0-use-vf1-vf31 enables vector projections. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* Two pairs of endpoints share a projection onto the segment at 0x40. */
struct Segment {
    u8 pad[0x40];
    Vec start, end, a0, a1, b0, b1;
};

/* matching device: reduce the dot product into the X lane. */
static inline f32 dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 result;
    asm("sll %0,%1,0" : "=r"(result) : "r"(v));
    return result;
}

/* matching device: insert 1.0 in W without changing the other three coordinates. */
static inline Vec point(Vec p)
{
    Words pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(1.0f), "r"(p));
    return (Vec)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w(pair), (Pair)p);
}

/* matching device: inline the VU scale and add for both interpolations. */
static inline Vec scale(Vec a, f32 s) { return __builtin_mips5900_vmulf(15, a, s, a); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

extern "C" void func_00542CC0(Segment *p, Vec pos, Vec *b, Vec *a, bool smooth)
{
    Vec offset = __builtin_mips5900_vsub(15, pos, p->start, pos);
    Vec d = __builtin_mips5900_vsub(15, p->end, p->start, p->end);
    f32 length = __builtin_sqrtf(dot(d, d));
    f32 x = dot(scale(d, 1.0f / length), offset);
    if (x < 0.0f)
        x = 0.0f;
    else
        x = x <? length;
    f32 t = x / length;

    Vec av = point(add(scale(p->a0, 1.0f - t), scale(p->a1, t)));
    Vec bv = point(add(scale(p->b0, 1.0f - t), scale(p->b1, t)));
    if (smooth) {
        *a = scale(add(*a, av), 0.5f);
        *b = scale(add(*b, bv), 0.5f);
    } else {
        *a = av;
        *b = bv;
    }
}
