#include "common.h"
#include "m2c_macros.h"

/* Passes the end of the countdown of an enemy spawner on to the action that is set for it, if there is one. */
void EnemySpawn_AnimTimerCallback_onTimeUp(void *arg0, s32 arg1) {
    void (***temp_t7)(void *, s32, s32);

    temp_t7 = M2C_FIELD(arg0, void (****)(void *, s32, s32), 8);
    if (temp_t7 == NULL) {
        goto block_2;
    }
    (**temp_t7)(temp_t7, M2C_FIELD(arg0, s32 *, 4), arg1);
block_2:
    return;
}
