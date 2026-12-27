#include "common.h"
#include "m2c_macros.h"

s32 getGameValues();
M2C_UNK Octaword_fromText();
void Variables_setNumber();
extern M2C_UNK D_006FA180;

/* Writes the playing time of Mesal Gear Solid to the game values. */
void mgsPlayStatus_setPlayTime(s32 arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = getGameValues();
    Octaword_fromText(sp, &D_006FA180);
    Variables_setNumber(temp_s0, sp, arg0);
}
