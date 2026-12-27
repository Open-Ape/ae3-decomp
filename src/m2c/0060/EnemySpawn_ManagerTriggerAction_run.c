#include "common.h"
#include "m2c_macros.h"

/* Lets the rounds of the leading spawner begin; called once when its trigger has come. */
void EnemySpawn_ManagerTriggerAction_run(s32 arg0, void *arg1) {
    M2C_FIELD(arg1, s8 *, 0xD7) = 1;
}
