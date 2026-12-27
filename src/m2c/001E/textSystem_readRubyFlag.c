#include "common.h"
#include "m2c_macros.h"

s32 getGameValues();
M2C_UNK Octaword_fromText();
s32 Variables_getNumber();
extern s8 D_0063F934;
extern M2C_UNK D_006DBBF0;

/* Takes over from the saved values of the game whether the small readings above Japanese signs are shown. */
void textSystem_readRubyFlag(void) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = getGameValues();
    Octaword_fromText(sp, &D_006DBBF0);
    D_0063F934 = Variables_getNumber(temp_s0, sp);
}
