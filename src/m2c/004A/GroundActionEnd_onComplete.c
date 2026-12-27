#include "common.h"
#include "m2c_macros.h"

/* When an action completes, runs its assigned follow-up with the ground machine and behavior if one is installed. */
void GroundActionEnd_onComplete(void *arg0) {
    void (***temp_t7)(void *, s32, s32);

    temp_t7 = M2C_FIELD(arg0, void (****)(void *, s32, s32), 0xC);
    if (temp_t7 == NULL) {
        goto block_2;
    }
    (**temp_t7)(temp_t7, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
block_2:
    return;
}
