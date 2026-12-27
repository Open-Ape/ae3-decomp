#include "common.h"
#include "m2c_macros.h"

/* Lets the bar move along its path, half a time step in each update, when the player has grabbed it. */
void Hanger_VWaitingForEscape_onFirstUpdate(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0x130) = 0.5f;
}
