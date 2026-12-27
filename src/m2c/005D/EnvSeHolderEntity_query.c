#include "common.h"
#include "name_compare.h"

extern u128 D_00718220; /* "iEnvSeHolder" */
extern u128 D_00718230; /* "MessagePipe" */

void *EnvSeHolderEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00718220)) return a0 + 0x80;
    if (nameDifference(a1, D_00718230) == 0) return a0 + 0x88;
    return 0;
}
