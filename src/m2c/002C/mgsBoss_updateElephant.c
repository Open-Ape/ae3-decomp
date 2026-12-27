#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"

M2C_UNK MGSBossCamera_approach(s32, QuadwordPair);
M2C_UNK MGSBossCamera_followPlayer(s32, s32);
M2C_UNK MGSBossCamera_viewBoss(s32, s32);
extern QuadwordPair D_006F9AC0;

/* Moves the camera of the elephant fight every frame: behind the player, or in front of the elephant while it holds
 * the player. */
s32 mgsBoss_updateElephant(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg2 == 0x1C) {
        MGSBossCamera_viewBoss(arg1, arg0);
    } else {
        MGSBossCamera_followPlayer(arg1, arg0);
    }
    MGSBossCamera_approach(arg1, COPY_QUADWORD_PAIR(D_006F9AC0));
    return arg3;
}
