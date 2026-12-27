#include "common.h"
#include "name_compare.h"

extern u128 D_0071CD60; /* "Trigger" */
extern u128 D_0071CD70; /* "MessagePipe" */

void *TieEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_0071CD60)) return a0 + 0x1B4;
    if (nameDifference(a1, D_0071CD70) == 0) return a0 + 0x1CC;
    return 0;
}
