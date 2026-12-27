#include "common.h"
#include "m2c_macros.h"

/* Switches the pause menu off when the game goes on or the player quits. */
void mgsPauseMenu_close(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0x18C) = -1;
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x180), s8 *, 0x30) = 0;
}
