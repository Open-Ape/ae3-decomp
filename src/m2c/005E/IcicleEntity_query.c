#include "common.h"
#include "name_compare.h"

extern u128 D_00718F90; /* "MessagePipe" */
extern u128 D_00718FA0; /* "Trigger" */

void *IcicleEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00718F90)) return a0 + 0x1A8;
    if (nameDifference(a1, D_00718FA0) == 0) return a0 + 0x1B8;
    return 0;
}
