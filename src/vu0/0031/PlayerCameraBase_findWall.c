/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the instruction schedule. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: preserve the subtraction order for all four lanes. */
static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

/* matching device: accumulate the length and use the VU reciprocal square root. */
static inline Vec Normalize(Vec v)
{
    /* matching device: vf0 holds the constant vector (0, 0, 0, 1). */
    register Vec z asm("vf0");
    /* matching device: accumulate the squared length in vf3. */
    register Vec d asm("vf3") = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(z, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* Trace fields inferred from the returned hit flag and paired vector loads. */
typedef struct {
    Words point;
    Words normal;
    u8 pad[8];
    s32 index;
    u8 hit;
} Trace;

void LineHit_construct(Trace *, Words, Words, s32, s32, s32);

/* Records the first hit point and normal with mask 1, then reports an obstruction only if a short trace through that
 * point also hits with mask 4. */
u8 PlayerCameraBase_findWall(void *self, Words *point, Words *normal, Words start, Words end)
{
    Trace a, b;
    LineHit_construct(&a, start, end, 0, 1, 0);
    if (!a.hit)
        return 0;
    Words position = a.point;
    *point = position;
    *normal = a.normal;
    Vec dir = Normalize(Sub((Vec)end, (Vec)start));
    Vec step = __builtin_mips5900_vpromotef(1.0f);
    step = __builtin_mips5900_vmulbc(15, dir, step, 1, step);
    Vec v = (Vec)position;
    /* matching device: complete the normal store before forming the endpoints. */
    asm("" : "+m"(*normal) : "r"(v));
    Vec hi = __builtin_mips5900_vadd(15, v, step, v);
    Vec lo = __builtin_mips5900_vsub(15, v, step, v);
    /* matching device: keep step live so lo reuses the position register. */
    asm("" : "+j"(lo) : "j"(step));

    LineHit_construct(&b, (Words)lo, (Words)hi, 0, 4, 0);
    return b.hit;
}
