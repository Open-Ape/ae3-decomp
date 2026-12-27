#include "common.h"
#include "m2c_macros.h"

s32 getGameValues();
M2C_UNK Octaword_fromText();
M2C_UNK Variables_getNumber();
extern M2C_UNK D_006FA180;

/* Reads the saved playing time of Mesal Gear Solid. */
s32 mgsPlayStatus_getPlayTime(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = getGameValues();
    Octaword_fromText(sp, &D_006FA180);
    return Variables_getNumber(temp_s0, sp);
}
