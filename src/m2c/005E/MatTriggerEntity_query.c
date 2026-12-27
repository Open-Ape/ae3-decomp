#include "common.h"
#include "name_compare.h"

extern u128 D_007196A0; /* "Trigger" */
extern u128 D_007196B0; /* "MessagePipe" */

void *MatTriggerEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_007196A0)) return a0 + 0x58;
    if (nameDifference(a1, D_007196B0) == 0) return a0 + 0x1F4;
    return 0;
}
