#include "common.h"
#include "name_compare.h"

extern u128 D_006D25E0;
extern u128 D_006D25F0;

/* Gives out the parts enemy and finishblow (the debris after the last blow) of the camera robot; 0 for every other name. */
void *enemy_Camera_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_006D25E0)) return a0 + 0x8;
    if (nameDifference(a1, D_006D25F0) == 0) return a0 + 0x9A0;
    return 0;
}
