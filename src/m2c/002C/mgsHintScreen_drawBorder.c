#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags();

/* Shows the bars at the edge of the screen as they are. */
s32 mgsHintScreen_drawBorder(s32 arg0) {
    Layout_setFlags(arg0, 8);
    return 0;
}
