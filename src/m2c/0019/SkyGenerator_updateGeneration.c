#include "common.h"
#include "m2c_macros.h"

M2C_UNK EnemyGenerator_update(s32);

/* Advances the sky generator's spawn schedule each frame in Generation. */
s32 SkyGenerator_updateGeneration(s32 arg0) {
    EnemyGenerator_update(arg0 + 0x7B8);
    return 0;
}
