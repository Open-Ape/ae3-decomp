#include "common.h"
#include "name_compare.h"

extern u128 D_0071C630; /* "MessagePipe" */
extern u128 D_0071C650; /* "QueryComment" */

void *RAfterCamEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_0071C630)) return a0 + 0x100;
    if (nameDifference(a1, D_0071C650) == 0) return a0 + 0x150;
    return 0;
}
