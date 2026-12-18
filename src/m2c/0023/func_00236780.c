#include "common.h"
#include "mmi.h"

/* The lookup and comparisons use two 16-byte halves per name. */
typedef struct { s128 low, high; } Name;

extern const Name D_006E8CB0, D_006E8CD0;
s32 func_002366F0(void);
const Name *func_00207F78(void);
s32 *func_00271764(void);
Name *func_003714A0(Name *, s32 *, void *);

s32 func_00236780(void)
{
    Name result, key;
    if (!func_002366F0())
        return 0;

    const Name *current = func_00207F78();
    u8 same = 0;
    /* matching device: share the high address while loading the low half directly. */
    register const Name *base asm("t6") = &D_006E8CB0;
    s128 low = D_006E8CB0.low;
    s128 high = base->high;
    /* matching device: keep the early mismatch and final byte result in t3. */
    register s32 empty asm("t3") = 0;

    result.low = low;
    result.high = high;
    /* matching device: retain the stack copy before comparing the current name. */
    asm("" :: "m"(result));
    if (EQ128(current->low, low))
        same = EQ128(current->high, high) != 0;
    if ((same ^ 1) != 0)
        return empty;

    s32 *owner = func_00271764();
    key = D_006E8CD0;
    func_003714A0(&result, owner, &key);

    /* matching device: finish the full-width test in v0 before narrowing to a byte. */
    register s32 test asm("v0") = EQ128_ZERO(result.low) && EQ128_ZERO(result.high);
    empty = (u8)test;
    asm("" : "+r"(empty));
    return empty;
}
