#include "common.h"
#include "m2c_macros.h"

/* Sets the animation of the bar for the spoken text back to its beginning. */
void mgsCodecScreen_resetTalkCrop(s32 arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 8) = 0;
}
