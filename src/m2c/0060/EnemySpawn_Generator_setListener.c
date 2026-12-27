#include "common.h"
#include "m2c_macros.h"

/* Sets who is told about every enemy that this spawner creates. */
void EnemySpawn_Generator_setListener(void *arg0, s32 arg1) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x54) = arg1;
}
