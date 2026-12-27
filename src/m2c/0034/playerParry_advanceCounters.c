#include "common.h"
#include "m2c_macros.h"

void playerParry_setCount(s32);
s32 playerParry_getCount();
void playerParry_setInterval(s32);
s32 playerParry_getInterval();

/* Advances the parry count and shortens any remaining interval on eligible strikes and when the player puts on a
 * costume. */
void playerParry_advanceCounters(void) {
    s32 temp_v0;

    playerParry_setCount(playerParry_getCount() + 1);
    temp_v0 = playerParry_getInterval();
    if (temp_v0 > 0) {
        playerParry_setInterval(temp_v0 - 1);
    }
}
