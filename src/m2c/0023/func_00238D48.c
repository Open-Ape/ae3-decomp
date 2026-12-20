#include "common.h"

typedef int Word4 __attribute__((vector_size(16)));
typedef short Half8 __attribute__((vector_size(16)));

/* Inferred from the two quadwords used by the sound lookup. */
typedef struct { s128 low, high; } Name;

s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);

static inline s32 allEqual(Half8 packed)
{
    s128 mask = (s128)packed;
    u64 differences = ~(u64)mask;
    s32 equal;
    /* matching device: test all four packed comparison flags at once. */
    asm("sltiu %0,%1,1" : "=r"(equal) : "r"(differences));
    return equal;
}

s32 func_00238D48(s128 position, const Name *src)
{
    Name name, empty;
    s128 zero = 0;
    s128 low = src->low;
    /* matching device: place the clear between the loads and keep the high half in t5. */
    register s128 high asm("t5");
    asm("sq %2,%0\n\tlq %1,%3" : "=m"(empty.low), "=r"(high)
        : "r"(zero), "m"(src->high), "r"(low));
    empty.high = zero;
    name.low = low;

    Word4 lower = __builtin_mips5900_pceqw((Word4)low, (Word4)(s128)0);
    /* matching device: finish the lower comparison before using the high half. */
    asm("" : "+r"(high) : "r"(lower));
    /* matching device: keep the upper word comparison in t6 for the delay slot. */
    register Word4 upper asm("t6");
    asm("pceqw %0,%1,$0" : "=r"(upper) : "r"(high));
    name.high = high;

    Half8 packed;
    /* matching device: pack the low mask after both word comparisons. */
    asm("ppach %0,$0,%1" : "=r"(packed) : "r"(lower));
    s32 isEmpty = 0;
    if (allEqual(packed))
        isEmpty = allEqual(__builtin_mips5900_ppach((Half8)(s128)0, (Half8)upper)) != 0;

    /* matching device: preserve the byte test after the short circuit. */
    asm("" : "+r"(isEmpty));
    if ((u8)isEmpty)
        return 0;
    return func_0036252C(&name, position, 0x40, 0x40, 0, 0, 0, 1.0f);
}
