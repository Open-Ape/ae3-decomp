#include "common.h"
#include "m2c_macros.h"

/* Returns the position of the player's head, from which distance and direction of sounds are measured if the option is
 * set. */
s128 SoundConfig_getPlayerPosition(void **arg0) {
    return M2C_FIELD(*arg0, s128 *, 0x30);
}
