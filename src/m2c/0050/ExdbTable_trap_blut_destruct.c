#include "common.h"
#include "m2c_macros.h"

M2C_UNK Exdbtrap_blut_destruct();
extern M2C_UNK ExdbTable_trap_blut_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Gives the rows with the settings for the command texts that breakable objects play back to their allocator and frees
 * their name index, but not the object. */
void ExdbTable_trap_blut_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_trap_blut_vtable;
    Exdbtrap_blut_destruct((u8 *)arg0 + 0xC);
    *var_s0 = &ExdbTable_vtable;
    return;
}
