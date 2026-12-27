#include "common.h"
#include "m2c_macros.h"

f32 Animator_getTime();

/* Time in seconds that the animation of the model has reached, 0 if it has none. */
f32 EntityModel_getMotionTime(void ****arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(**arg0, s32 *, 0xFC);
    if (temp_t7 != 0) {
        return Animator_getTime(temp_t7, 0);
    }
    return 0.0f;
}
