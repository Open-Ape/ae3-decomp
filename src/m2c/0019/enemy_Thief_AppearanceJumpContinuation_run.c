#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_dro_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_Thief_enterMesh(s32);

/* Attempts to start navigation and requests the encounter sequence when the appearance jump lands. */
void enemy_Thief_AppearanceJumpContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    enemy_Thief_enterMesh(arg2 + 0x10);
    zak_dro_Machine_dispatch(arg2, 7);
}
