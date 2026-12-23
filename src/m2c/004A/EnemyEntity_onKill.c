#include "common.h"
#include "m2c_macros.h"

extern s32 D_0063DA98;

void EnemyEntity_onKill(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 0x48)(arg0);
    D_0063DA98 -= 1;
}
