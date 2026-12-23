#include "common.h"
#include "m2c_macros.h"

void EnemyEntity_onTouch(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 0x40)(arg0);
}
