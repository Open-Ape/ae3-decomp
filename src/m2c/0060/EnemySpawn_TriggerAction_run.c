#include "common.h"
#include "m2c_macros.h"

M2C_UNK State_enemyspawn_startSpawn(s32);

/* Starts one appearance of an enemy; called once when the trigger of a single spawner has come. */
void EnemySpawn_TriggerAction_run(s32 arg0, s32 arg1) {
    State_enemyspawn_startSpawn(arg1);
}
