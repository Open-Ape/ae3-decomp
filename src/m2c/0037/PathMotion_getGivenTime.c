#include "common.h"
#include "m2c_macros.h"

/* Time in seconds that was set from outside for the path. */
f32 PathMotion_getGivenTime(void **arg0) {
    return M2C_FIELD(*arg0, f32 *, 0x114);
}
