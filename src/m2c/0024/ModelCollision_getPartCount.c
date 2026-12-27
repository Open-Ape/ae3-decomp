#include "common.h"
#include "m2c_macros.h"

/* Returns how many collision meshes the model has; nobody calls it. */
s32 ModelCollision_getPartCount(void **arg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    return (s32) (M2C_FIELD(temp_t7, s32 *, 8) - M2C_FIELD(temp_t7, s32 *, 4)) >> 2;
}
