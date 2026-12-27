#include "common.h"
#include "m2c_macros.h"

void PlayerEffects_startGlare(void *);
extern s32 D_006975AC;

/* Clears the delay on new voice lines and restarts the glare when the player puts on the starting costume. */
void PlayerEffects_reset(void *arg0) {
    D_006975AC = 0;
    PlayerEffects_startGlare(arg0);
}
