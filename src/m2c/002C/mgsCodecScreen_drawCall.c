#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags();

/* Shows the call sign that blinks while the radio rings. */
void mgsCodecScreen_drawCall(s32 a0) {
    Layout_setFlags(a0, 8);
}
