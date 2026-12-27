#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dVector_copy(M2C_UNK *, s32);
extern M2C_UNK D_0069A480;

/* Sets the offset that is added to all positions of the drawing functions that take float vectors. No caller in the
 * game. */
void dmaPacket_setPositionOffset(s32 arg0) {
    I3dVector_copy(&D_0069A480, arg0);
}
