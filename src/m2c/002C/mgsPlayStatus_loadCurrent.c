#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSPlayStatus_load(s8 *);
extern s8 D_00693A28;

/* Called when the player is made and after a save file was read, to get ammunition, health and time from the game
 * values. */
void mgsPlayStatus_loadCurrent(void) {
    MGSPlayStatus_load(&D_00693A28);
}
