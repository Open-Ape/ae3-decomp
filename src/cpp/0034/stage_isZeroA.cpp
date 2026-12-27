#include "common.h"
#include "name_compare.h"

struct Name { u128 low, high; };

extern "C" {
extern const Name D_007127A0;
void *stage_getAreaName(void);
}

static inline bool same(const Name &a, const Name &b)
{
    /* matching device: use the packed equality helper for each half of the name. */
    return sameName(a.low, b.low) && sameName(a.high, b.high);
}

/* Checks for the exact area name zero_a, where the strike skips the special escape roll and the extra camera effects
 * for the last monkey. */
extern "C" s32 stage_isZeroA(void)
{
    const Name *current = static_cast<const Name *>(stage_getAreaName());
    return same(*current, Name(D_007127A0));
}
