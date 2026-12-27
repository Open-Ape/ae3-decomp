#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbEnemyProfile_destruct();
M2C_UNK operator_delete();
extern M2C_UNK ExdbTable_EnemyProfile_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Drops the table with the settings for the kinds of enemies and frees the object; ExdbTableDestroyer calls it for
 * each entry when tables are unloaded. */
void ExdbTable_EnemyProfile_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_EnemyProfile_vtable;
    ExdbEnemyProfile_destruct((u8 *)arg0 + 0xC);
    *var_s0 = &ExdbTable_vtable;
    operator_delete(var_s0);
    return;
}
