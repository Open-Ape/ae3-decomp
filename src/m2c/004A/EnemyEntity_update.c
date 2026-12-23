#include "common.h"
#include "m2c_macros.h"

void EnemyEntity_update(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 0x38)(arg0);
}
