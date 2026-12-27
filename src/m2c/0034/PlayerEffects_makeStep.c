#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerEffects_raiseDust();
M2C_UNK PlayerEffects_playStepSound(s32, s32);

/* Combines the ground effects and sounds for a step, jump, landing or impact. */
void PlayerEffects_makeStep(s32 arg0, s32 arg1) {
    PlayerEffects_raiseDust(arg0, arg1);
    PlayerEffects_playStepSound(arg0, arg1);
}
