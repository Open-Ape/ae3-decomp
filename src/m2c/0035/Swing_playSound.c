#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerEffects_playSoundAtBody(s32, s32);

/* Plays the optional swing sound at the player, duplicating the sound request made at the start of a swing. */
void Swing_playSound(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x118);
    if (temp_t7 != 0) {
        PlayerEffects_playSoundAtBody(M2C_FIELD(arg0, s32 *, 0) + 0x3D0, temp_t7);
    }
}
