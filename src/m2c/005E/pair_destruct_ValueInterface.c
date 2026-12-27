#include "common.h"
#include "m2c_macros.h"

M2C_UNK allocator_destruct_base_Char();
M2C_UNK allocator_destruct_Char();
M2C_UNK string_Rep_M_dispose();

/* Frees the name of an entry of the map of named values. */
void pair_destruct_ValueInterface(s32 *arg0) {
    u8 sp[0x10];
    string_Rep_M_dispose(*arg0 - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(arg0);
}
