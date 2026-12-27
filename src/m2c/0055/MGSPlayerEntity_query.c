#include "common.h"
#include "name_compare.h"

extern u128 D_007008D0; /* "player" */
extern u128 D_007008E0; /* "force" */

void *MGSPlayerEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_007008D0)) return a0 + 0x58;
    if (nameDifference(a1, D_007008E0) == 0) return a0 + 0x60;
    return 0;
}
