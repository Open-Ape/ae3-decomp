#include "common.h"
#include "m2c_macros.h"

extern void *D_0063F8E4;

/* Replaces pure red, green, yellow, blue or white in a text by the shade from the table font_clut.exdb; other colors
 * stay as they are. */
s32 fontColors_fromPlainColor(s32 arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (D_0063F8E4 == NULL) {
        goto block_19;
    }
    if (arg0 == 0xFF0000) {
        goto block_3;
    }
    goto block_5;
block_3:
    return M2C_FIELD(D_0063F8E4, s32 *, 0);
block_5:
    if (arg0 == 0xFF00) {
        goto block_7;
    }
    goto block_9;
block_7:
    return M2C_FIELD(D_0063F8E4, s32 *, 4);
block_9:
    if (arg0 == 0xFFFF00) {
        goto block_11;
    }
    goto block_13;
block_11:
    return M2C_FIELD(D_0063F8E4, s32 *, 8);
block_13:
    if (arg0 == 0xFF) {
        goto block_15;
    }
    goto block_17;
block_15:
    return M2C_FIELD(D_0063F8E4, s32 *, 0xC);
block_17:
    var_v0 = arg0;
    if (arg0 != 0xFFFFFF) {
        goto block_19;
    }
    var_v0 = M2C_FIELD(D_0063F8E4, s32 *, 0x10);
block_19:
    return var_v0;
}
