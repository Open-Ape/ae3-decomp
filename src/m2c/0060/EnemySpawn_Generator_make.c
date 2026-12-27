#include "common.h"
#include "m2c_macros.h"

M2C_UNK EnemyGenerator_request(void *, s32);

/* Asks the spawner for the given number of enemies, unless a request is still under way. */
void EnemySpawn_Generator_make(void *arg0, s32 arg1) {
    EnemyGenerator_request(M2C_FIELD(arg0, s32 *, 4) + 0x5C, arg1);
}
