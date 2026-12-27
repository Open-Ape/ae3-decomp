#include "common.h"
#include "m2c_macros.h"

/* The point in the world that the camera of a range looks at; asked by the camera. */
s128 RangeCameraTarget_getPoint(void *arg0) {
    return M2C_FIELD(arg0, s128 *, 0x10);
}
