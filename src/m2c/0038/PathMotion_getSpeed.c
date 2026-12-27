#include "common.h"
#include "m2c_macros.h"

/* Speed factor along the path, read by round trip, loop trip and boat trip. */
f32 PathMotion_getSpeed(void **arg0) {
    return M2C_FIELD(*arg0, f32 *, 0x118);
}
