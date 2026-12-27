#include "common.h"
#include "m2c_macros.h"

s32 getGameValues();
M2C_UNK Octaword_fromText();
void Variables_setNumber();
extern M2C_UNK D_006FA170;

/* Writes the number in which ammunition, health and chosen weapon of the player are packed. */
void mgsPlayStatus_setPlayerStatus(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = getGameValues();
    Octaword_fromText(sp, &D_006FA170);
    Variables_setNumber(temp_s0, sp, arg0);
}
