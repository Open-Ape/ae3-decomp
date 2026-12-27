#include "common.h"
#include "m2c_macros.h"

s32 EffectHandle_isAlive();
void *EffectHandle_following();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Overrides the saved mode before stopping a live effect. */
s32 enemyEffect_stopWithMode(M2C_UNK *arg0, s32 arg1) {
    s32 *temp_v0;
    s32 ret;

    if (EffectHandle_isAlive(arg0) == 0) {
        ret = 0;
    } else {
        temp_v0 = EffectHandle_following(arg0);
        temp_v0[1] = arg1;
        temp_v0[0] = 2;
        ret = enemyEffect_stop(arg0);
    }
    return ret;
}
