#include "common.h"
#include "m2c_macros.h"

/* Sets the filter for a texture that is drawn smaller than it is, including the choice of mipmap levels. No caller in
 * the game. */
void GsTexture_setMinFilter(void *arg0, s64 arg1) {
    M2C_FIELD(arg0, s64 *, 0x18) = (s64) ((M2C_FIELD(arg0, s64 *, 0x18) & ~0x1C0) | (arg1 << 6));
}
