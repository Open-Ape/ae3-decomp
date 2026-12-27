#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_idle_Machine_dispatch(s32, M2C_UNK, s32);

/* Requests a jump from the idle machine when the spawn ambush animation ends. */
void GroundContinuation_JumpOutOfAmbush_run(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a2;

    temp_a2 = arg2 + 0x4BC;
    enemy_idle_Machine_dispatch(temp_a2, 2, temp_a2);
}
