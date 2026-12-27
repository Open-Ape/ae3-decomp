#include "common.h"
#include "m2c_macros.h"

/* Passes a hit on to the hanging action of the monkey in the air. */
s32 monkey_AirborneProcess_onHit(void *arg0) {
    s32 var_v0;
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        var_v0 = M2C_FIELD(*temp_t7, s32 (**)(void **), 8)(temp_t7);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
