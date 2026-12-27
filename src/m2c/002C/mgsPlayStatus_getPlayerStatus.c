#include "common.h"
#include "m2c_macros.h"

s32 getGameValues();
M2C_UNK Octaword_fromText();
M2C_UNK Variables_getNumber();
extern M2C_UNK D_006FA170;

/* Reads the number in which ammunition, health and chosen weapon of the player are packed. */
s32 mgsPlayStatus_getPlayerStatus(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = getGameValues();
    Octaword_fromText(sp, &D_006FA170);
    return Variables_getNumber(temp_s0, sp);
}
