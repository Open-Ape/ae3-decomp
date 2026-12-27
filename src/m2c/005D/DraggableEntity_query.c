#include "common.h"
#include "name_compare.h"

extern u128 D_00717EA0; /* "Trigger" */
extern u128 D_00717EB0; /* "iDraggalbe" */

void *DraggableEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00717EA0)) return a0 + 0x5C;
    if (nameDifference(a1, D_00717EB0) == 0) return a0 + 0x58;
    return 0;
}
