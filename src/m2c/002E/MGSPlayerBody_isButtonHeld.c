#include "common.h"
#include "m2c_macros.h"

/* Tells whether the button with this bit number is held down. */
s32 MGSPlayerBody_isButtonHeld(void *arg0, s32 arg1) {
    return ((u32) M2C_FIELD(arg0, u32 *, 0x6E0) >> arg1) & 1;
}
