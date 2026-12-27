#include "common.h"
#include "m2c_macros.h"

M2C_UNK ExdbCostumeConfig_destruct();
extern M2C_UNK ExdbTable_CostumeConfig_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Gives the rows with the settings for costumes of the player back to their allocator and frees their name index, but
 * not the object. */
void ExdbTable_CostumeConfig_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_CostumeConfig_vtable;
    ExdbCostumeConfig_destruct((u8 *)arg0 + 0xC);
    *var_s0 = &ExdbTable_vtable;
    return;
}
