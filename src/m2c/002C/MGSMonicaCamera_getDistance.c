#include "common.h"
#include "m2c_macros.h"

/* Tells the radar how far a security camera can see before a wall stops its view. */
f32 MGSMonicaCamera_getDistance(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0xDC);
}
