#include "common.h"
#include "m2c_macros.h"

/* Runs the assigned follow-up, if present, when Bearclaw finishes. */
void GroundBearclawEnd_onComplete(void *arg0) {
    void (***temp_t7)(void *, s32, s32);

    temp_t7 = M2C_FIELD(arg0, void (****)(void *, s32, s32), 0xC);
    if (temp_t7 == NULL) {
        goto block_2;
    }
    (**temp_t7)(temp_t7, M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8));
block_2:
    return;
}
