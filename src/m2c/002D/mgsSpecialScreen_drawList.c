#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags();

/* Shows the opened list for one more frame without moving it; returns 0. */
s32 mgsSpecialScreen_drawList(s32 a0) {
    Layout_setFlags(a0, 8);
    return 0;
}
