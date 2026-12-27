#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_btk_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_Butanko_enterMesh(s32);

/* Attempts to start navigation and requests idle on landing from the appearance jump. */
void enemy_Butanko_AppearanceJumpContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    enemy_Butanko_enterMesh(arg2 + 0x10);
    zak_btk_Machine_dispatch(arg2, 9);
}
