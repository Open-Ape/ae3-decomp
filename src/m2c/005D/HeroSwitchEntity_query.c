#include "common.h"
#include "name_compare.h"

extern u128 D_00718AD0; /* "MessagePipe" */
extern u128 D_00718AE0; /* "Trigger" */

void *HeroSwitchEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00718AD0)) return a0 + 0xEC;
    if (nameDifference(a1, D_00718AE0) == 0) return a0 + 0xF4;
    return 0;
}
