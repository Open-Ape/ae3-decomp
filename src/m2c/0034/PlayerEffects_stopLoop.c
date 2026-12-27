#include "common.h"
#include "m2c_macros.h"

M2C_UNK sound_stop(s32, M2C_UNK);
s32 SHandle_isAlive(s32, s32);
extern s32 D_00697640;

/* Stops one of the player's two lasting sounds if it is still playing. */
void PlayerEffects_stopLoop(s32 arg0, s32 arg1) {
    s32 *temp_s0;

    temp_s0 = &(&D_00697640)[arg1];
    if (SHandle_isAlive(*temp_s0, arg1 * 4) & 0xFF) {
        sound_stop(*temp_s0, 0);
        *temp_s0 = 0;
    }
}
