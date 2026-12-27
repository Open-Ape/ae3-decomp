#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 and vf0 for the reciprocal square root. */
typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

/* Names are inferred from the updates here and in Trail_startAtFrame. */
struct Segment {
    Vec start;
    Vec end;
    Vec direction;
    Vec size;
    const char *effect;
    u8 pad44[0x10];
    f32 width;
};

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec a, f32 f)
{
    return __builtin_mips5900_vmulf(15, a, f, a);
}

static inline Vec products(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 low(Vec v)
{
    f32 f;
    /* matching device: read the packed low lane as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline Vec point(Vec v)
{
    /* matching device: interleave the new W with the original Z. */
    s128 t = m2c_ee_ppacw_bits(1.0f, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

/* Sets both end points, the unit direction between them and the size (width, length * width, width). */
extern "C" void Trail_setEnds(Segment *s, s128 start, s128 end)
{
    if (s->effect) {
        Vec a = (Vec)start;
        Vec b = (Vec)end;
        Vec delta = sub(b, a);
        Vec first = point((Vec)start);
        Vec last = point((Vec)end);
        s->start = first;
        s->end = last;
        Vec sq = products(delta, delta);
        /* matching device: keep both end points and their packed copies live through the length calculation. */
        asm("" : : "j"(a), "j"(b), "r"(last), "r"(first));
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
        s->direction = scale(delta, inv);
        /* matching device: copy the displacement before measuring its length. */
        Vec travel = __builtin_mips5900_vmove(15, delta, delta);
        f32 width = s->width;
        f32 length = __builtin_sqrtf(low(products(travel, travel)));
        s->size = (Vec)m2c_ee_vec4_bits(width, length * width, width, 0.0f);
    }
}
