#include "common.h"
#include "m2c_macros.h"

/* Tells the camera of a pole where to look: the aim point that the pole stores here every frame. */
s128 BarCameraTarget_getPoint(void *arg0) {
    return M2C_FIELD(arg0, s128 *, 0x10);
}
