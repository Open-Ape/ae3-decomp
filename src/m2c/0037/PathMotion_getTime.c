#include "common.h"
#include "m2c_macros.h"

/* Time in seconds at which the object now is on its path. */
f32 PathMotion_getTime(void **arg0) {
    return M2C_FIELD(*arg0, f32 *, 0x120);
}
