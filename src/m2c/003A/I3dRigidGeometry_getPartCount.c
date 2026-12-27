#include "common.h"
#include "m2c_macros.h"

/* Returns the number of parts of a node of type 69 (rigid geometry); no caller. */
u32 I3dRigidGeometry_getPartCount(void *arg0) {
    return (u32) (M2C_FIELD(M2C_FIELD(arg0, void **, 8), s32 *, 0x14) << 8) >> 8;
}
