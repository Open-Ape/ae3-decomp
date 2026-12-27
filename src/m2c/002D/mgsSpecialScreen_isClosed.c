#include "common.h"
#include "m2c_macros.h"

extern void *D_00693CDC;

/* Tells whether the player has left the screen with results and extras. */
s32 mgsSpecialScreen_isClosed(void) {
    return (u16) M2C_FIELD(D_00693CDC, u16 *, 0xE0) >= 5U;
}
