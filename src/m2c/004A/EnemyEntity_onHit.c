#include "common.h"
#include "m2c_macros.h"

void EnemyEntity_onHit(void **arg0) {
    M2C_FIELD(*arg0, M2C_UNK (**)(void **), 0x3C)(arg0);
}
