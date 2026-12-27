#include "common.h"
#include "m2c_macros.h"

M2C_UNK MotionLayers_applyToAnimator();
s32 (***playerCamera_findInterface())(M2C_UNK);

/* Passes the motions on to the animator before the model is drawn, once after each update. */
void MotionLayers_apply(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x10) != 0) {
        MotionLayers_applyToAnimator(arg0);
        M2C_FIELD(arg0, u8 *, 0x10) = 0U;
    }
}
