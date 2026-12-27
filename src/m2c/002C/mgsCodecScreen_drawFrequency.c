#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags();

/* Shows the radio frequency during the call. */
void mgsCodecScreen_drawFrequency(s32 a0) {
    Layout_setFlags(a0, 8);
}
