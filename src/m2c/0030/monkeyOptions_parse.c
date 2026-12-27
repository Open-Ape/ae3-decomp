#include "common.h"
#include "m2c_macros.h"

void monkeyOptions_destructAtExit();
struct Name;
M2C_UNK LetterFlags_construct(M2C_UNK *, M2C_UNK *);
s32 LetterFlags_parse(M2C_UNK *, s32);
M2C_UNK atexit(void (*)());
extern M2C_UNK D_00706248;
extern s8 D_00741838;
extern M2C_UNK D_00741840;

/* Turns the option letters in the settings of a monkey into bits; builds the list of allowed letters on the first call. */
s32 monkeyOptions_parse(s32 arg0) {
    if (D_00741838 == 0) {
        LetterFlags_construct(&D_00741840, &D_00706248);
        D_00741838 = 1;
        atexit(monkeyOptions_destructAtExit);
    }
    return LetterFlags_parse(&D_00741840, arg0 + 0x1E0);
}
