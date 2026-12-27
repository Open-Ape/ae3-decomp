#include "common.h"
#include "m2c_macros.h"

extern void *D_00693A18;

/* Puts the hint screen to rest after the player has left it. */
void mgsHintScreen_close(void) {
    M2C_FIELD(D_00693A18, s16 *, 0x198) = -1;
}
