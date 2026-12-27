#include "common.h"
#include "name_compare.h"

extern u128 D_006D3C70;
extern u128 D_006D3C80;

/* Gives out the parts enemy and Trigger of the big robot; 0 for every other name. */
void *enemy_MonkeyRobot_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_006D3C70)) return a0 + 0x8;
    if (nameDifference(a1, D_006D3C80) == 0) return a0 + 0x10;
    return 0;
}
