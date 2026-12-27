#include "common.h"
#include "m2c_macros.h"

M2C_UNK bgm_unload(s32);
extern s32 D_00744CD8;

/* Removes the loaded music of a costume, before another one is loaded or when the player opens the music collection of
 * the gallery. */
void costumeBgm_unload(void) {
    bgm_unload(D_00744CD8);
}
