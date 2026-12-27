#include "common.h"
#include "m2c_macros.h"

/* Sets how far beyond the picture triangles may reach before they are cut: a factor between the exact window and the
 * largest area of the chip. */
s32 I3dRender_setGuardBandBlend(void *arg0, f32 fparg0) {
    M2C_FIELD(arg0, f32 *, 0x70B0) = fparg0;
    return 0;
}
