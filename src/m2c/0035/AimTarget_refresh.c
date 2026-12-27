#include "common.h"
#include "m2c_macros.h"

void *AimTarget_getEntity(void *);
s128 getAimPoint(void *);

/* Updates the position and aim point from a live entity and calls the refresh hook even when the entity is gone. */
void AimTarget_refresh(void *arg0) {
    void *temp_v0;

    temp_v0 = AimTarget_getEntity(arg0);
    if (temp_v0 != NULL) {
        M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_v0, s128 *, 0x30);
        M2C_FIELD(arg0, s128 *, 0x20) = getAimPoint(temp_v0);
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 8)(arg0);
}
