#include "common.h"
#include "m2c_macros.h"

extern void *D_00693A18;

/* Tells whether the player has left the hint screen; the title and the pause menu wait for it. */
s32 mgsHintScreen_isClosed(void) {
    return (u16) M2C_FIELD(D_00693A18, u16 *, 0x198) >= 0xBU;
}
