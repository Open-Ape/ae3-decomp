/* matching device: -mvu0-use-vf1-vf31 with -fno-schedule-insns keeps the three
   products interleaved and leaves the lane transfers next to the square roots. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* matching device: read the low word of a vector as a float */
static inline f32 getX(Vec v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* The dot product divided by both lengths gives the cosine of the angle in XYZ. */
f32 func_00107000(Vec a0, Vec b0)
{
    /* matching device: keep both input vectors live for the third product */
    register Vec a asm("vf3") = a0;
    register Vec b asm("vf4") = b0;
    __asm__("" : "+j"(a), "+j"(b));
    Vec aa = __builtin_mips5900_vmul(15, a, a, a);
    Vec bb = __builtin_mips5900_vmul(15, b, b, b);
    aa = __builtin_mips5900_vaddbc(11, aa, aa, 2, aa);
    bb = __builtin_mips5900_vaddbc(11, bb, bb, 2, bb);
    /* matching device: accumulate X and Y before the dot product */
    __asm__("" : "+j"(aa), "+j"(bb), "+j"(a));
    Vec ab = __builtin_mips5900_vmul(15, a, b, a);
    aa = __builtin_mips5900_vaddbc(15, aa, aa, 4, aa);
    bb = __builtin_mips5900_vaddbc(15, bb, bb, 4, bb);
    ab = __builtin_mips5900_vaddbc(11, ab, ab, 2, ab);
    f32 x = getX(aa);
    ab = __builtin_mips5900_vaddbc(15, ab, ab, 4, ab);
    /* matching device: transfer the second squared length before the first
       square root and keep it in t7 through the two FPU delay cycles. */
    register s128 bits asm("t7") = (s128)bb;
    f32 aLen;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(aLen) : "f"(x), "r"(bits));
    /* matching device: leave f0 available for the dot product. */
    register f32 y asm("$f1") = getX((Vec)bits);
    asm("" : "+f"(y));
    f32 dot = getX(ab);
    /* matching device: wait for the dot product transfer before the second root. */
    f32 bLen;
    asm("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(bLen) : "f"(y), "f"(dot));
    return dot / (aLen * bLen);
}
