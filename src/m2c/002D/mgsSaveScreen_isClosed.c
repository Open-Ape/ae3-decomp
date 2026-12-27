#include "common.h"
#include "m2c_macros.h"

extern void *D_00693CCC;

/* Tells whether the player has left the save screen; the callers ask this each frame before they go on. */
s32 mgsSaveScreen_isClosed(void) {
    return (u16) M2C_FIELD(D_00693CCC, u16 *, 0x564) >= 6U;
}
