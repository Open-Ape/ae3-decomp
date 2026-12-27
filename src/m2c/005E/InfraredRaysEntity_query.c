#include "common.h"
#include "name_compare.h"

extern u128 D_00719110; /* "Trigger" */
extern u128 D_00719120; /* "MessagePipe" */

void *InfraredRaysEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00719110)) return a0 + 0x190;
    if (nameDifference(a1, D_00719120) == 0) return a0 + 0x1A8;
    return 0;
}
