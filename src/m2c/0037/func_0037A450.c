#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline Words Pair(f32 x, f32 y)
{
    Words p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = Pair(z, w);
    Words xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

f32 func_0036DA14(f32);

void func_0037A450(u128 *out, f32 t, f32 scale)
{
    if (t < 0.15f)
        *out = Pack(scale * func_0036DA14(t * 100.0f), 0.0f, 0.0f, 1.0f);
    else
        *out = Pack(0.0f, 0.0f, 0.0f, 1.0f);
}
