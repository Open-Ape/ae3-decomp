#include "common.h"
#include "m2c_macros.h"

M2C_UNK Exdbb_YellowParam_destruct();
extern M2C_UNK ExdbTable_b_YellowParam_vtable;
extern M2C_UNK ExdbTable_vtable;

/* Gives the rows with the settings for the boss Yellow back to their allocator and frees their name index, but not the
 * object. */
void ExdbTable_b_YellowParam_destruct(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &ExdbTable_b_YellowParam_vtable;
    Exdbb_YellowParam_destruct(arg0 + 3);
    *var_s0 = &ExdbTable_vtable;
    return;
}
