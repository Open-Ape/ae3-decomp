#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00720CA0;

/* Returns the size of one of the library's 36 structures, or -1; the game compares them to check that library and
 * program fit together. */
s32 i3d_getStructSize(u32 arg0) {
    s32 var_v0;

    var_v0 = -1;
    if (arg0 >= 0x24U) {
        goto block_2;
    }
    var_v0 = ((s32 *)&D_00720CA0)[arg0];
block_2:
    return var_v0;
}
