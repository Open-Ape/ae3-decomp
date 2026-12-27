#include "common.h"
#include "m2c_macros.h"

M2C_UNK costumeBgm_load();
extern u8 preference_disable_bgm;
extern M2C_UNK *D_006477E8;

/* Loads the music and the voices of a costume, in boss areas without the music's samples; called while the player
 * transforms and before some stages begin. */
void music_loadCostume(s32 arg0) {
    if (preference_disable_bgm == 0) {
        costumeBgm_load(arg0, *D_006477E8 != NULL);
    }
}
