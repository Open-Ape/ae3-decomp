#include "common.h"
#include "m2c_macros.h"

M2C_UNK Octaword_fromText();
M2C_UNK sprintf();
extern M2C_UNK D_006E6D00;

/* Name of the variable that says whether the player has seen a real-time demo already. */
void *strDemo_getSeenKey(void *arg0, s32 arg1) {
    u8 sp[0x20];
    sprintf(sp, &D_006E6D00, arg1);
    Octaword_fromText(arg0, sp);
    return arg0;
}
