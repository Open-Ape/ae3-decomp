#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK **D_00693ED0;

/* The menu of the title screen calls it when the player leaves the minigame and the picture is black. */
void MGSTitleScene_requestExit(void) {
    M2C_FIELD(D_00693ED0, s32 *, 8) = (s32) (M2C_FIELD(D_00693ED0, s32 *, 8) | 4);
}
