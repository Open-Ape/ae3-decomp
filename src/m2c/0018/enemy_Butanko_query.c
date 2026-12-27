#include "common.h"
#include "name_compare.h"

extern u128 D_006D0DF0;
extern u128 D_006D0E00;

/* Gives out the parts enemy and finishblow (the debris after the last blow) of the Butanko robot; 0 for every other
 * name. */
void *enemy_Butanko_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_006D0DF0)) return a0 + 8;
    if (nameDifference(a1, D_006D0E00) == 0) return a0 + 0xD90;
    return 0;
}
