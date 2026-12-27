#include "common.h"
#include "m2c_macros.h"

/* Runs the action of the enemy spawner after its trigger has come; called once. */
void EnemySpawn_TriggerCallback_run(void *arg0, s32 arg1) {
    void **temp_t7;

    temp_t7 = M2C_FIELD(arg0, void ***, 8);
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **, s32, s32), 4)(temp_t7, M2C_FIELD(arg0, s32 *, 4), arg1);
    }
}
