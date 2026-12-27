/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic below. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

static inline f32 GetY(u128 v)
{
    Words rotated = __builtin_mips5900_prot3w((Words)v);
    f32 y;
    /* matching device: extract the low word of the rotated vector. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(rotated));
    return y;
}

/* matching device: add all four lanes with a full write mask. */
static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

/* matching device: subtract the two positions in VU0 registers. */
static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

/* matching device: multiply all four lanes by the scalar. */
static inline Vec Scale(Vec a, f32 b)
{
    return __builtin_mips5900_vmulf(15, a, b, a);
}

Words mgsPlayer_getPosition(void);
f32 Vector_dot(Vec, Vec);

/* Tells whether the player is closer than 10 units to a point and gives the move along the ground that brings the
 * player back to that distance. */
s32 mgsSnake_findPlayerPush(Vec *out, Words point)
{
    Words other = mgsPlayer_getPosition();
    other = (Words)SetY((u128)other, GetY((u128)point));
    Vec delta = Sub((Vec)other, (Vec)point);
    f32 square = Vector_dot(delta, delta);

    f32 length = __builtin_sqrtf(square);
    Vec diff = Sub((Vec)other, (Vec)point);
    /* matching device: vf0 supplies one in its W lane for the reciprocal square root. */
    register Vec z asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, diff, diff, diff);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    if (length < 10.0f) {
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(z, 8, d, 1));
        Vec dir = __builtin_mips5900_vmulf(15, diff, inv, diff);
        *out = Sub(Add((Vec)point, Scale(dir, 10.0f)), (Vec)other);
        return 1;
    }
    return 0;
}
