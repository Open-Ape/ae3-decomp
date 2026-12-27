#include "common.h"
#include "m2c_macros.h"

/* Releases the view of a motion that the handle opened; the callers free the handle afterwards. */
void I3dMotionHandle_destruct(void ***arg0) {
    void **temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
}
