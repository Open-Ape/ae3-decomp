#include "common.h"
#include "name_compare.h"

extern u128 D_006D0DF0;
extern u128 D_006D0E00;
extern u128 D_006D56D0;
extern u128 D_006D56E0;






/* Gives out the parts enemy and enemy_manager of the elephant robot; 0 for every other name. */
void *Elephant_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_006D56D0)) return a0 + 12;
    if (nameDifference(a1, D_006D56E0) == 0) return a0 + 0x14;
    return 0;
}
