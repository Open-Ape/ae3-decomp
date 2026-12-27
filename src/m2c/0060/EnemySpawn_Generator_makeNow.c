#include "common.h"
#include "m2c_macros.h"

M2C_UNK EnemyGenerator_request(void *, s32);

/* Same as the plain request for enemies; the generators that are known make no difference between the two. */
void EnemySpawn_Generator_makeNow(void *arg0, s32 arg1) {
    EnemyGenerator_request(M2C_FIELD(arg0, s32 *, 4) + 0x5C, arg1);
}
