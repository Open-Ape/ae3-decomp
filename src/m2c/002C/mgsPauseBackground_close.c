#include "common.h"
#include "m2c_macros.h"

/* Switches the background of the pause menu off when the player leaves the pause. */
void mgsPauseBackground_close(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = -1;
}
