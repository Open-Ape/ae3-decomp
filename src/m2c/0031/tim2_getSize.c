#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);

/* Number of bytes for a TIM2 picture with 32 bits per pixel, with its head. */
s32 tim2_getSize(s32 arg0, s32 arg1) {
    return (arg0 * arg1 * 4) + 0x100;
}
