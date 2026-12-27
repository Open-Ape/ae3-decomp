#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags();

/* Shows the main picture of the radio during the call. */
void mgsCodecScreen_drawMain(s32 a0) {
    Layout_setFlags(a0, 8);
}
