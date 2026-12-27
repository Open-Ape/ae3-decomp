#include "common.h"

u8 isPlayer();

/* Whether the object is the player. */
s32 entity_isPlayer(s32 arg0) {
    return isPlayer(arg0);
}
