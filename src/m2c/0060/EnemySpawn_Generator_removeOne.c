#include "common.h"
#include "m2c_macros.h"

/* One enemy of this spawner is gone, so it counts one less; the enemy tells its generator. */
void EnemySpawn_Generator_removeOne(void *arg0) {
    void *temp_t5;

    temp_t5 = M2C_FIELD(arg0, void **, 4);
    M2C_FIELD(temp_t5, s32 *, 0xE0) = (s32) (M2C_FIELD(temp_t5, s32 *, 0xE0) - 1);
    M2C_FIELD(temp_t5, s32 *, 0x68) = (s32) (M2C_FIELD(temp_t5, s32 *, 0x68) - 1);
}
