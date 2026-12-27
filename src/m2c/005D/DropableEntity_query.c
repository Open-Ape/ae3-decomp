#include "common.h"
#include "name_compare.h"

extern u128 D_00718040; /* "Trigger" */
extern u128 D_00718050; /* "MessagePipe" */

void *DropableEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00718040)) return a0 + 0x58;
    if (nameDifference(a1, D_00718050) == 0) return a0 + 0x420;
    return 0;
}
