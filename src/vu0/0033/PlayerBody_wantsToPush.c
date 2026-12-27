/* matching device: enable VU0 for the position difference. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

typedef float Vec __attribute__((vector_size(16)));

/* matching device: vf0 provides one in the W lane. */
register Vec unit asm("vf0");

static inline f32 GetX(Words v)
{
    f32 x;
    /* matching device: read X without converting the bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec LengthSquared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

s32 PlayerBody_hasInput(void *, s32);
s128 PlayerBody_getLeftDirection(void *);

static inline f32 Absolute(f32 y)
{
    /* matching device: keep the absolute height difference in the FPU. */
    asm("abs.s %0,%1" : "=f"(y) : "f"(y));
    return y;
}

/* Checks whether the grounded player is pressing the left stick toward a push target within four units of the player's
 * height. */
s32 PlayerBody_wantsToPush(void *self)
{
    /* matching device: share one register for the early exits and the dot test. */
    register s32 result asm("t4");
    if (!M2C_FIELD(self, u8 *, 0x910) || M2C_FIELD(self, s32 *, 0x84C) || !PlayerBody_hasInput(self, 2)) {
        result = 0;
done:
        return result;
    }

    result = 0;
    Vec pos = (Vec)SetY(M2C_FIELD(self, s128 *, 0x20), M2C_FIELD(self, f32 *, 0x5C));
    Vec target = M2C_FIELD(self, Vec *, 0x900);
    s128 delta = (s128)__builtin_mips5900_vsub(15, target, pos, target);
    f32 y = GetX(__builtin_mips5900_prot3w((Words)delta));
    if (!(4.0f < Absolute(y))) {
        f32 zero = 0.0f;
        /* matching device: keep the horizontal vector in vf1 for normalization. */
        register Vec flat asm("vf1") = (Vec)SetY(delta, zero);
        Vec sq = LengthSquared(flat);
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
        Vec dir = __builtin_mips5900_vmulf(15, flat, inv, sq);
        /* matching device: keep the flat input separate from the saved direction. */
        asm("" : "+j"(dir) : "j"(flat));
        Vec facing = (Vec)PlayerBody_getLeftDirection(self);

        result = 0;
        /* matching device: accumulate the dot product in the facing register. */
        asm("vmul.xyzw %0,%1,%0" : "+j"(facing) : "j"(dir));
        facing = __builtin_mips5900_vaddbc(11, facing, facing, 2, facing);
        facing = __builtin_mips5900_vaddbc(15, facing, facing, 4, facing);
        /* matching device: receive the packed dot product in t3. */
        register Words total asm("t3") = (Words)facing;
        /* matching device: preserve the transfer to t3 before extracting the low lane. */
        asm("" : "+r"(total));
        if (!(GetX(total) <= zero))
            result = 1;
    }
    goto done;
}
