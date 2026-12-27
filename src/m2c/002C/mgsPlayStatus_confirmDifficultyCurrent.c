#include "common.h"
#include "m2c_macros.h"

M2C_UNK MGSPlayStatus_confirmDifficulty(s8 *);
extern s8 D_00693A28;

/* Called by the title menu when the player accepts a difficulty. */
void mgsPlayStatus_confirmDifficultyCurrent(void) {
    MGSPlayStatus_confirmDifficulty(&D_00693A28);
}
