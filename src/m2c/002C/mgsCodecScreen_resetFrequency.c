#include "common.h"
#include "m2c_macros.h"

/* Sets the animation of the radio frequency back to its beginning. */
void mgsCodecScreen_resetFrequency(s32 arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 8) = 0;
    M2C_FIELD(arg1, s32 *, 0x18) = 0;
}
