#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsPlayer_setCollisionFilter(M2C_UNK);

/* Ends the fight against the power loader or the flying saucer; collision tests are normal again. */
void mgsBoss_endPowerLoaderOrUfo(void) {
    mgsPlayer_setCollisionFilter(0);
    mgsCamera_ignoreObject(0);
}
