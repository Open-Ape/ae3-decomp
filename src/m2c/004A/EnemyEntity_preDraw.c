#include "common.h"
#include "m2c_macros.h"

void EnemyEntity_preDraw(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 0x30)(arg0);
}
