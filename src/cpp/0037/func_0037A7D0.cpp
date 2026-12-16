#include "common.h"

struct Name { u128 a, b; };
extern "C" s32 func_00362178(const Name &);
typedef int Words __attribute__((mode(V4SI)));
typedef short Halves __attribute__((mode(V8HI)));

/* matching device: reduce the packed word comparisons to a scalar flag. */
static inline bool isZero(u128 v)
{
    Words eq = __builtin_mips5900_pceqw((Words)v, (Words)(u128)0);
    Halves h = __builtin_mips5900_ppach((Halves)(u128)0, (Halves)(u128)eq);
    /* matching device: keep the mask in t7 so the EE zero test uses all four lanes. */
    register s32 ok asm("t7");
    /* matching device: invert the four packed comparison results together. */
    __asm__("nor %0,$0,%1" : "=r"(ok) : "r"(h));

    ok = !ok;
    return ok;
}

extern "C" void func_0037A7D0(const Name &src)
{
    Name copy;
    /* matching device: keep the default value as a separate local for the EE frame. */
    Name zero;
    zero.a = 0;
    zero.b = 0;
    copy = src;
    int empty = isZero(copy.a) && isZero(copy.b);
    if (!(u8)empty)
        func_00362178(copy);
}
