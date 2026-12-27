#include "common.h"
#include "name_compare.h"

extern u128 D_00718300; /* "Trigger" */
extern u128 D_00718330; /* "MessagePipe" */

void *FogHandlerEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00718300)) return a0 + 0x58;
    if (nameDifference(a1, D_00718330) == 0) return a0 + 0x348;
    return 0;
}
