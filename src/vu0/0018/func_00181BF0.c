#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 point, f32 y)
{
    Words lo;
    /* matching device: replace the second word while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(point));
    Double hi = __builtin_mips5900_pcpyud((Double)point, (Double)point);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)lo);
}

static inline f32 X(Vec v)
{
    f32 x;
    /* matching device: extract the low word without spilling to memory. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline Vec Sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec Scale(Vec v, f32 scale)
{
    return __builtin_mips5900_vmulf(15, v, scale, v);
}

static inline f32 Root(f32 x)
{
    /* matching device: the EE square root reads and writes f1. */
    register f32 result asm("$f1");
    /* matching device: retain the two delay slots before the square root. */
    __asm__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Mul(Vec a, Vec b)
{
    return __builtin_mips5900_vmul(15, a, b, a);
}

static inline f32 Y(u128 p)
{
    return X((Vec)__builtin_mips5900_prot3w((Words)p));
}

s128 func_00181BF0(const u128 *from, const u128 *to, f32 speed)
{
    u128 end = *to;
    u128 start = *from;
    u128 b = SetY(end, 0);
    u128 a = SetY(start, 0);
    Vec delta = Sub((Vec)b, (Vec)a);
    f32 height = Y(end) - Y(start);
    f32 one = 1.0f;
    f32 time = Root(X(Sum(Mul(delta, delta)))) / speed;
    Vec velocity = Scale(delta, one / time);
    return SetY((u128)velocity, (height - time * time * -60.0f) / time);
}
