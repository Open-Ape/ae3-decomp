#include "common.h"
#include "m2c_macros.h"

M2C_UNK std_ios_base_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK std_basic_ios_char_vtable;

/* Destroys the part that all character streams share and frees its memory. */
void std_basic_ios_char_delete(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &std_basic_ios_char_vtable;
    std_ios_base_destruct_base((u8 *)arg0 + 8);
    operator_delete(var_s0);
    return;
}
