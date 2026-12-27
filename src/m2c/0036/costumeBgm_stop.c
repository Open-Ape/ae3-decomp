#include "common.h"
#include "m2c_macros.h"

void bgm_stop(s32, M2C_UNK);
extern s32 D_00744CD8;

/* Stops the music of the costume, when the player takes it off or all music ends. */
void costumeBgm_stop(void) {
    bgm_stop(D_00744CD8, 0);
}
