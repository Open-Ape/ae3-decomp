#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbAnimSimSpring_destruct();
M2C_UNK operator_delete();
extern M2C_UNK ExdbTable_AnimSimSpring_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Drops the table with the settings for simulated springs and wings on models and frees the object; ExdbTableDestroyer
 * calls it for each entry when tables are unloaded. */
void ExdbTable_AnimSimSpring_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_AnimSimSpring_vtable;
    ExdbAnimSimSpring_destruct((u8 *)arg0 + 0xC);
    *var_s0 = &ExdbTable_vtable;
    operator_delete(var_s0);
    return;
}
