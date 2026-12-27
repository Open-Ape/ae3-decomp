#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectHandle_remove(s32);

/* Ends the glare and the two energy effects at the player; used by the destructors. */
void PlayerEffects_removeEffects(s32 arg0) {
    EffectHandle_remove(arg0 + 4);
    EffectHandle_remove(arg0 + 8);
    EffectHandle_remove(arg0 + 0xC);
}
