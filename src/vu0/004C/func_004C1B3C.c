/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

/* The callee tests its fourth integer argument before writing a pointer through it. */
s128 func_0021BD3C(void *, s128, s128, f32, void **);

/* matching device: reduce the vector in VU0 before taking the scalar square root. */
static inline f32 lengthOf(Vec delta)
{
    Vec sum = __builtin_mips5900_vmul(15, delta, delta, delta);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    union { s32 bits; f32 value; } x;
    f32 length;
    /* matching device: extract the low word before the FPU transfer. */
    asm("sll %0,%1,0" : "=r"(x.bits) : "r"((s128)sum));
    /* matching device: preserve the EE square root delay. */
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(length) : "f"(x.value));
    return length;
}

s128 func_004C1B3C(void *self, s128 start, s128 end, void **hit)
{
    struct { s128 result, start; } pair;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)end, (Vec)start, (Vec)end);
    pair.start = start;
    f32 length = lengthOf(delta);
    if (hit)
        *hit = NULL;

    /* matching device: keep the numerator live across division to separate the quotient. */
    f32 one = 1.0f;
    register f32 reciprocal asm("$f2") = one / length;
    asm("" : "+f"(reciprocal) : "f"(one));
    /* matching device: only the low word is read by the x broadcast. */
    s128 scale;
    asm("" : "=r"(scale) : "0"(reciprocal));
    Vec direction = __builtin_mips5900_vmulbc(15, delta, (Vec)scale, 1, delta);
    pair.result = func_0021BD3C(self, start, (s128)direction, length, hit);

    /* matching device: form the fallback address in t6 before testing the result. */
    register s128 *selected asm("t6") = &pair.start;
    asm("" : "+r"(selected));
    selected = m2c_ee_ne128(pair.result, 0) ? &pair.result : selected;
    return *selected;
}
