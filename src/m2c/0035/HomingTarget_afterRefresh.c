#include "common.h"

void **AimTarget_getEntity(void *);
s32 HomingTarget_showSight(void *, s32);

/* Keeps the sight visible while enabled and the target is live, removing it when either condition fails. */
void HomingTarget_afterRefresh(void *object)
{
    s32 enabled;
    if (AimTarget_getEntity(object) != NULL) {
        enabled = *((u8 *)object + 0x74) != 0;
    } else {
        enabled = 0;
    }
    HomingTarget_showSight(object, enabled);
}
