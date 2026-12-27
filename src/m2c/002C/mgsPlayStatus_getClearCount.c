#include "common.h"
#include "m2c_macros.h"

s32 getGameValues();
M2C_UNK Octaword_fromText();
M2C_UNK Variables_getNumber();
extern M2C_UNK D_006FA190;

/* Reads how often Mesal Gear Solid was finished. */
s32 mgsPlayStatus_getClearCount(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = getGameValues();
    Octaword_fromText(sp, &D_006FA190);
    return Variables_getNumber(temp_s0, sp);
}
