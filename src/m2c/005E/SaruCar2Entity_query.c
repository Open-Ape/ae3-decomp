#include "common.h"
#include "name_compare.h"

extern u128 D_00719A80; /* "InfTransmitter" */
extern u128 D_00719A90; /* "iMonkeyCar" */

void *SaruCar2Entity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_00719A80)) return a0 + 0x1C0;
    if (nameDifference(a1, D_00719A90) == 0) return a0 + 0xC14;
    return 0;
}
