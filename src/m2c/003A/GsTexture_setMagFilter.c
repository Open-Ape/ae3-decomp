#include "common.h"
#include "m2c_macros.h"

/* Sets the filter for a texture that is drawn larger than it is: 0 nearest pixel, 1 linear. No caller in the game. */
void GsTexture_setMagFilter(void *arg0, s64 arg1) {
    M2C_FIELD(arg0, s64 *, 0x18) = (s64) ((M2C_FIELD(arg0, s64 *, 0x18) & ~0x20) | (arg1 << 5));
}
