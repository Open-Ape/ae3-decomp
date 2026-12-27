#include "common.h"
#include "m2c_macros.h"

/* Tells whether queries also hit the back faces of the triangles of a collision file. */
s32 I3dCollisionData_isTwoSided(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x12) == 1;
}
