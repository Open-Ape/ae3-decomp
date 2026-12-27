#include "common.h"
#include "name_compare.h"

extern u128 D_00718830; /* "Trigger" */
extern u128 D_00718840; /* "MessagePipe" */

void *HangerEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00718830)) return a0 + 0x1A0;
    if (nameDifference(a1, D_00718840) == 0) return a0 + 0x1D0;
    return 0;
}
