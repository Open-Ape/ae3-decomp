#include "common.h"
#include "m2c_macros.h"

s128 IReviveEntity_getName();

/* Asks a Revive object for its part iReviveEntity, through which the level script adds the places where the player
 * returns. */
s32 ReviveEntity_getInterface(void **arg0) {
    return M2C_FIELD(*arg0, s32 (**)(void **, s128), 8)(arg0, IReviveEntity_getName());
}
