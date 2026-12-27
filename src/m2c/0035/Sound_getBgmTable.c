#include "common.h"
#include "m2c_macros.h"

extern s8 *D_00697F10;

/* Gives the table that lists every piece of background music with its files. */
s32 Sound_getBgmTable(void) {
    return M2C_FIELD(D_00697F10, s32 *, 0x18);
}
