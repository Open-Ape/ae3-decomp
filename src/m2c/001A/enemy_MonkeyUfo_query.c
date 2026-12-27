#include "common.h"
#include "name_compare.h"

extern u128 D_006D0DF0;
extern u128 D_006D0E00;
extern u128 D_006D4A20;
extern u128 D_006D4A30;






/* Gives out the parts enemy and monkey_ride (its seat) of the UFO; 0 for every other name. */
void *enemy_MonkeyUfo_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_006D4A20)) return a0 + 8;
    if (nameDifference(a1, D_006D4A30) == 0) return a0 + 0x10;
    return 0;
}
