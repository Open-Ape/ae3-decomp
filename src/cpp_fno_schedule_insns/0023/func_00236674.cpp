/* matching device: -fno-schedule-insns preserves the order of the packed key loads. */
#include "common.h"
#include "mmi.h"

struct Name { u128 low, high; };

extern "C" {
extern const Name D_006E8C50;
void *func_00207F78(void);
void *func_00290F68(s32);
}

static inline bool same(const Name &a, const Name &b)
{
    /* matching device: use the packed equality helper for each half of the name. */
    return EQ128(a.low, b.low) && EQ128(a.high, b.high);
}

extern "C" bool func_00236674(void)
{
    const Name *current = static_cast<const Name **>(func_00290F68((s32)func_00207F78()))[0x68 / 4];
    Name copy;
    const Name *base = &D_006E8C50;
    /* matching device: hold the first half in t5 until the second half is loaded. */
    register u128 low asm("t5") = D_006E8C50.low;
    u128 high = base->high;
    /* matching device: finish both loads before copying either half. */
    asm("" : "+r"(high), "+r"(low));
    copy.low = low;
    copy.high = high;
    return same(*current, copy);
}
