#include "common.h"
#include "m2c_macros.h"

/* matching device: enable VU0 registers for the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: insert the scalar into y while preserving x. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (s128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), (Pair)lo);
}

static inline Vec SumXYZ(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: extract the low vector word with EE sign extension. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Root(f32 x)
{
    f32 result;
    /* matching device: preserve the two latency slots before sqrt.s. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

static inline Vec Normalize(Vec v, Vec lengthSquared)
{
    /* matching device: vf0 supplies the constant w component. */
    register Vec unit asm("vf0");
    f32 scale = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, lengthSquared, 1));
    return __builtin_mips5900_vmulf(15, v, scale, v);
}

void func_00331B0C(void *self, s128 delta, f32 limit)
{
    f32 zero = 0.0f;
    Vec step = (Vec)SetY(delta, zero);
    Vec old = M2C_FIELD(self, Vec *, 0x10);
    Vec sum = __builtin_mips5900_vadd(15, old, step, old);
    Vec square = __builtin_mips5900_vmul(15, sum, sum, sum);
    /* matching device: keep the vector used for the scale in vf3. */
    register Vec direction asm("vf3") = __builtin_mips5900_vmove(15, sum, sum);
    __asm__("" : "+j"(direction));
    s128 output = (s128)sum;
    /* matching device: keep the normalization reduction separate from the length comparison. */
    __asm__("" : "+j"(sum) : "j"(square));
    /* matching device: reduce the length into vf2. */
    register Vec normSquared asm("vf2") = __builtin_mips5900_vmul(15, sum, sum, sum);
    normSquared = __builtin_mips5900_vaddbc(11, normSquared, normSquared, 2, normSquared);
    /* matching device: hold the partial sum in vf2 during the scalar length calculation. */
    __asm__("" : "+j"(normSquared));
    Vec lengthSquared = SumXYZ(square);
    f32 length = Root(GetX(lengthSquared));
    /* matching device: issue the last reduction after the square root. */
    __asm__("" : "+j"(normSquared) : "f"(length));
    normSquared = __builtin_mips5900_vaddbc(15, normSquared, normSquared, 4, normSquared);
    s32 clamp = limit < length ? 1 : 0;
    if (clamp & 0xFF) {
        /* matching device: feed the reciprocal square root directly from vf2. */
        __asm__("" : "+j"(normSquared));
        Vec normalized = Normalize(direction, normSquared);
        /* matching device: broadcast the scalar in vf1. */
        register Vec factor asm("vf1") = __builtin_mips5900_vpromotef(limit);
        __asm__("" : "+j"(factor));
        output = (s128)__builtin_mips5900_vmulbc(15, normalized, factor, 1, factor);
    }
    s128 flat = SetY(output, zero);
    M2C_FIELD(self, f32 *, 4) = zero;
    M2C_FIELD(self, f32 *, 0) = zero;
    M2C_FIELD(self, s128 *, 0x10) = flat;
    M2C_FIELD(self, s128 *, 0x30) = flat;
    M2C_FIELD(self, s128 *, 0x20) = flat;
}
