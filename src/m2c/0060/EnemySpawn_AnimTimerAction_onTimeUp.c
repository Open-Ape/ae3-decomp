#include "common.h"
#include "m2c_macros.h"

M2C_UNK EnemyGenerator_request();
M2C_UNK enemySpawn_releaseEnemy();

/* When the countdown of a spawner is over: releases the waiting enemy, and asks for one first if its appearance was
 * delayed by sdelay. */
void EnemySpawn_AnimTimerAction_onTimeUp(s32 arg0, void *arg1) {
    if (M2C_FIELD(arg1, f32 *, 0xD0) > 0.0f) {
        EnemyGenerator_request(arg1 + 0x5C, 1);
    }
    enemySpawn_releaseEnemy(arg1 + 0xE8);
}
