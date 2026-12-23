#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A4B78;

s32 boss_EnemyManager_006A4B00_getStateName(s32 arg0, s32 arg1) {
    if (arg1 > 0) {
        goto block_2;
    }
    return ((s32 *)&D_006A4B78)[arg1];
block_2:
    return 0;
}
