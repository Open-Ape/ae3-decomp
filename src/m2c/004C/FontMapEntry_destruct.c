#include "common.h"
#include "m2c_macros.h"

M2C_UNK allocator_destruct_base_Char();
M2C_UNK allocator_destruct_Char();
M2C_UNK string_Rep_M_dispose();

/* Releases the file name of an entry of the font map; the font itself is not deleted. */
void FontMapEntry_destruct(s32 *arg0) {
    u8 sp[0x10];
    string_Rep_M_dispose(*arg0 - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(arg0);
}
