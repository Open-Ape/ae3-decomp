#include "common.h"
#include "m2c_macros.h"

/* Tells the radar how wide a security camera sees: degrees from the middle of its view to the edge. */
f32 MGSMonicaCamera_getHalfAngle(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0xD4);
}
