#include "common.h"
#include "m2c_macros.h"

M2C_UNK Exdbarea_se_table_destruct();
extern M2C_UNK ExdbTable_area_se_table_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Gives the rows with the settings for the sound effects of the stage areas (probably) back to their allocator and
 * frees their name index, but not the object. */
void ExdbTable_area_se_table_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_area_se_table_vtable;
    Exdbarea_se_table_destruct((u8 *)arg0 + 0xC);
    *var_s0 = &ExdbTable_vtable;
    return;
}
