#include "common.h"
#include "m2c_macros.h"

M2C_UNK Exdbvar_map_destruct();
extern M2C_UNK ExdbTable_var_map_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Gives the rows with the settings for sound and traps that are looked up by name back to their allocator and frees
 * their name index, but not the object. */
void ExdbTable_var_map_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_var_map_vtable;
    Exdbvar_map_destruct((u8 *)arg0 + 0xC);
    *var_s0 = &ExdbTable_vtable;
    return;
}
