#include "common.h"
#include "m2c_macros.h"

/* Asks in every frame whether the trigger of an enemy spawner has come, and starts its action the first time. */
void EnemySpawn_TriggerWatcher_update(void *arg0) {
    s32 (***temp_t7)(void *, void *);
    s32 (***temp_t7_2)(void *, void *);
    void *var_s0;

    var_s0 = arg0;
    temp_t7 = M2C_FIELD(arg0, s32 (****)(void *, void *), 4);
    if (temp_t7 != NULL) {
        if ((**temp_t7)(temp_t7, arg0) != 0) {
            if (M2C_FIELD(var_s0, u8 *, 0) == 0) {
                temp_t7_2 = M2C_FIELD(var_s0, s32 (****)(void *, void *), 4);
                M2C_FIELD(*temp_t7_2, void (**)(s32 (***)(void *, void *), void *), 4)(temp_t7_2, var_s0);
                M2C_FIELD(var_s0, u8 *, 0) = 1U;
            }
        }
    }
}
