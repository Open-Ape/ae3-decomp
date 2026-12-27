#include "common.h"
#include "m2c_macros.h"

/* How the car moves, as a velocity in units per second. */
s128 CarCameraTarget_getMovement(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), s128 *, 0x870);
}
