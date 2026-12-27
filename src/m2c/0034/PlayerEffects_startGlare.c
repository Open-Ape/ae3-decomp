#include "common.h"
#include "m2c_macros.h"

void PlayerEffects_playAtJoint(void *, void *, s32, const char *, f32);
extern const char D_00711D98[];

/* Attaches the glare to the player's head and resets the wind fade when the player's effects restart. */
void PlayerEffects_startGlare(void *arg0) {
    PlayerEffects_playAtJoint(arg0, arg0 + 4, 2, D_00711D98, 1.0f);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}
