#include "common.h"
#include "name_compare.h"

extern u128 D_0071CC90; /* "subCameraIF" */
extern u128 D_0071CCA0; /* "Trigger" */

void *SubCameraEntity_query(u8 *a0, u128 a1)
{
    if (sameName(a1, D_0071CC90)) return a0 + 0x60;
    if (nameDifference(a1, D_0071CCA0) == 0) return a0 + 0xC8;
    return 0;
}
