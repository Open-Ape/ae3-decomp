#include "common.h"
#include "m2c_macros.h"

/* Sets how fast round trip, loop trip and boat trip run along the path, 1 is normal speed; the other trips ignore it. */
void PathMotion_setSpeed(void **arg0, f32 fparg0) {
    M2C_FIELD(*arg0, f32 *, 0x118) = fparg0;
}
