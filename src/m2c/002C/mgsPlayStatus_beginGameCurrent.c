#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSPlayStatus_beginGame();
extern s8 D_00693A28;

/* Called by the title scene right after the game values were cleared for a new game. */
void mgsPlayStatus_beginGameCurrent(void) {
    MGSPlayStatus_beginGame(&D_00693A28);
}
