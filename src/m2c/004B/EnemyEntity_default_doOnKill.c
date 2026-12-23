#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00278004(s32);

void EnemyEntity_default_doOnKill(void *arg0) {
    func_00278004(M2C_FIELD(arg0, s32 *, 0xE4));
}
