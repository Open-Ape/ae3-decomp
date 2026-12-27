#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags();

/* Shows the bars at the edges of the screen for one more frame without moving them; returns 0. */
s32 mgsSpecialScreen_drawBorder(s32 arg0) {
    Layout_setFlags(arg0, 8);
    return 0;
}
