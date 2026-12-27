#include "common.h"
#include "m2c_macros.h"

s32 EffectHandle_isAlive();
void *EffectHandle_following(u16 *arg0);
void *EffectHandle_placement(u16 *arg0);
void EffectPlacement_setMatrix(void *, void *);

/* Refreshes the placement of a running effect from the current matrix and reports whether it was alive. */
s32 enemyEffect_updateMatrix(M2C_UNK *arg0, s32 arg1) {
    s32 *temp_v0;
    s32 ret;

    if (EffectHandle_isAlive(arg0) == 0) {
        ret = 0;
    } else {
        temp_v0 = EffectHandle_following((u16 *)arg0);
        temp_v0[5] = 0;
        temp_v0[0] = 2;
        EffectPlacement_setMatrix(EffectHandle_placement((u16 *)arg0), (void *)arg1);
        ret = 1;
    }
    return ret;
}
