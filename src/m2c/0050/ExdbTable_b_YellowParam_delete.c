#include "common.h"
#include "m2c_macros.h"

M2C_UNK Exdbb_YellowParam_destruct();
M2C_UNK operator_delete();
extern M2C_UNK ExdbTable_b_YellowParam_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Drops the table with the settings for the boss Yellow and frees the object; ExdbTableDestroyer calls it for each
 * entry when tables are unloaded. */
void ExdbTable_b_YellowParam_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_b_YellowParam_vtable;
    Exdbb_YellowParam_destruct(arg0 + 3);
    *var_s0 = &ExdbTable_vtable;
    operator_delete(var_s0);
    return;
}
