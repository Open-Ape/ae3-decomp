#include "common.h"

/* plzcw on a scalar (count of leading sign bits minus 1); the builtin needs a 128-bit operand and
   EE GCC cannot widen an int to TImode without extra instructions */
static inline s32 PLzcW(s32 x)
{
    s32 r;
    __asm__ __volatile__("plzcw %0,%1" : "=r"(r) : "r"(x));
    return r;
}

/* number of bits needed to hold n - 1 (ceil(log2(n)) for n > 1) */
s32 func_003ACFA0(s32 n)
{
    return 31 - PLzcW(n - 1);
}
