#include "common.h"
#include "m2c_macros.h"

s32 EffectHandle_isAlive();
void *EffectHandle_following(u16 *arg0);

s32 enemyEffect_updateMatrix(M2C_UNK *arg0, s32 arg1);

/* Changes a live effect's saved stop mode and refreshes its transform. */
s32 enemyEffect_updateMatrixAndStopMode(M2C_UNK *arg0, s32 arg1, s32 arg2) {
    s32 *temp_v0;
    s32 ret;

    if (EffectHandle_isAlive(arg0) == 0) {
        ret = 0;
    } else {
        temp_v0 = EffectHandle_following((u16 *)arg0);
        temp_v0[1] = arg2;
        temp_v0[0] = 2;
        ret = enemyEffect_updateMatrix(arg0, arg1);
    }
    return ret;
}
