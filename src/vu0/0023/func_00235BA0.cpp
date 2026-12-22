#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pairs __attribute__((vector_size(16)));

static inline f32 GetX(Vec v)
{
    f32 f;
    /* matching device: read the low word of a vector as a float. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 GetY(Vec v) { return GetX((Vec)__builtin_mips5900_prot3w((Words)v)); }

/* Clears the height of a vector. */
static inline Vec flatten(Vec v)
{
    Pairs high = __builtin_mips5900_pcpyud((Pairs)v, (Pairs)v);
    Pairs low;
    /* matching device: interleave x with zero, which clears y. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(0.0f), "r"(v));
    return (Vec)__builtin_mips5900_pcpyld(high, low);
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(d);
}

/* Partial layout: a view cone with range and height limits. */
struct Wave {
    f32 angle, cosine, radius, height, center;
    u8 wide;
    bool blocked;
};

struct Trace {
    Words point, normal;
    u8 pad[0xC];
    u8 hit;
};

static inline bool less(f32 a, f32 b) { return a < b; }

extern "C" void func_0029023C(Trace *, Vec, Vec, s32, s32, s32);

/* Tests whether a target is inside the cone, and optionally whether the line to it is clear. */
extern "C" bool func_00235BA0(const Wave *wave, Vec origin, Vec view, Vec target, bool *inside)
{
    *inside = 0;
    Vec delta = __builtin_mips5900_vsub(15, target, origin, delta);
    bool outside = less(wave->height, __builtin_fabsf(GetY(delta) - wave->center));
    if (outside)
        return false;
    Vec flat = flatten(delta);
    f32 distance = __builtin_sqrtf(dot(flat, flat));
    if (distance > wave->radius)
        return false;
    Vec direction = __builtin_mips5900_vmulf(15, flat, 1.0f / distance, flat);
    if (wave->cosine > -1.0f) {
        bool behind = less(dot(direction, view), wave->cosine);
        if (behind)
            return false;
    }
    *inside = 1;
    if (wave->blocked) {
        Trace trace;
        func_0029023C(&trace, target, origin, 0, wave->wide ? 3 : 1, 0);
        if (trace.hit)
            return false;
    }
    return true;
}
