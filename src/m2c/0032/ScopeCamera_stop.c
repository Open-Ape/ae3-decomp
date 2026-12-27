#include "common.h"
#include "m2c_macros.h"

M2C_UNK screenGhost_start(f32, f32);
M2C_UNK FirstPersonHelp_show(s32, M2C_UNK);
M2C_UNK camera_playZoomDownSound();
s32 FirstPersonHelp_get(M2C_UNK);

/* Ends the view through the player's eyes: closes the help and plays the zoom sound. */
void ScopeCamera_stop(void) {
    FirstPersonHelp_show(FirstPersonHelp_get(0), 3);
    screenGhost_start(0.15f, 0.5f);
    camera_playZoomDownSound();
}
