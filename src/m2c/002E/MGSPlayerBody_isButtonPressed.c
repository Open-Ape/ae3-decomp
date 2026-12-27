#include "common.h"
#include "m2c_macros.h"

/* Tells whether the button with this bit number was pressed in this frame. */
s32 MGSPlayerBody_isButtonPressed(void *arg0, s32 arg1) {
    return ((u32) M2C_FIELD(arg0, u32 *, 0x6DC) >> arg1) & 1;
}
