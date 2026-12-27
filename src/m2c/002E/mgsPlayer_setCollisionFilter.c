#include "common.h"
#include "m2c_macros.h"

extern void *D_00693D28;

/* At the start of some boss fights the boss is given here, probably so that the wall and edge tests of the player
 * leave it out; 0 at the end. */
void mgsPlayer_setCollisionFilter(s32 arg0) {
    if (D_00693D28 != NULL) {
#ifdef VERSION_SCPS_15096
        M2C_FIELD(D_00693D28, s32 *, 0x76C) = arg0;
#else
        M2C_FIELD(D_00693D28, s32 *, 0x774) = arg0;
#endif
    }
}
