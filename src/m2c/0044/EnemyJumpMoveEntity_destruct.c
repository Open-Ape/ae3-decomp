#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_destruct();
extern M2C_UNK Entity_vtable;
extern M2C_UNK EnemyJumpMoveEntity_vtable;

void EnemyJumpMoveEntity_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &EnemyJumpMoveEntity_vtable;
    EntityHandle_destruct((u8 *)arg0 + 0x58);
    *var_s0 = &Entity_vtable;
    return;
}
