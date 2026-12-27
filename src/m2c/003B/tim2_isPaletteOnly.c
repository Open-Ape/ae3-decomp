#include "common.h"
#include "m2c_macros.h"

/* Tells whether a picture entry of a TIM2 file has no pixels, which means that it is only a palette. No caller. */
s32 tim2_isPaletteOnly(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x11) == 0;
}
