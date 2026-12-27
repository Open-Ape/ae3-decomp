#include "common.h"
#include "m2c_macros.h"

M2C_UNK ClutAnimation_destruct();
M2C_UNK EntityHandle_destruct();
M2C_UNK EnemyDebris_destruct();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK operator_delete();
extern M2C_UNK GroundEnemy_vtable;

/* Releases the ground enemy's owned resources and frees its storage on virtual deletion. */
void GroundEnemy_delete(M2C_UNK **arg0) {
    u8 *var_s0;

    var_s0 = (u8 *)arg0;
    *(M2C_UNK **)var_s0 = &GroundEnemy_vtable;
    EnemyDebris_destruct((u8 *)arg0 + 0x8C8);
    ClutAnimation_destruct(var_s0 + 0x2D0);
    ClutAnimation_destruct(var_s0 + 0x278);
    EntityHandle_destruct(var_s0 + 0x168);
    EntityHandle_destruct(var_s0 + 0x160);
    operator_delete(var_s0);
}
