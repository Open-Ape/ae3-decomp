#include "common.h"
#include "m2c_macros.h"

extern void *D_00693D28;

/* Sets the health of the player if he exists; the boss Metal fills it up to 10 at the end of the scene in which he
 * kills him. */
void mgsPlayer_setHealth(s32 arg0) {
    if (D_00693D28 != NULL) {
        M2C_FIELD(D_00693D28, s32 *, 0x70C) = arg0;
    }
}
