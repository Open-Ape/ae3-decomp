#include "common.h"
#include "mmi.h"

struct Name { u128 low, high; };

extern "C" {
extern const Name D_007127A0;
void *func_00207F78(void);
}

static inline bool same(const Name &a, const Name &b)
{
    /* matching device: use the packed equality helper for each half of the name. */
    return EQ128(a.low, b.low) && EQ128(a.high, b.high);
}

extern "C" s32 func_0034AB70(void)
{
    const Name *current = static_cast<const Name *>(func_00207F78());
    return same(*current, Name(D_007127A0));
}
