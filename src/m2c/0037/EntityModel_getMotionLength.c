#include "common.h"
#include "m2c_macros.h"

f32 Animator_getLength();

/* Length of the current animation of the model in seconds, 0 if it has none. */
f32 EntityModel_getMotionLength(void ****arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(**arg0, s32 *, 0xFC);
    if (temp_t7 != 0) {
        return Animator_getLength(temp_t7, 0);
    }
    return 0.0f;
}
