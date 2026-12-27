#include "common.h"
#include "m2c_macros.h"

/* The point that belongs to the target of a demo camera; it stays at the origin of the world. */
s128 DemoLauncherCameraTarget_getPoint(void *arg0) {
    return M2C_FIELD(arg0, s128 *, 0x10);
}
