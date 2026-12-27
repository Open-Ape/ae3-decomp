#include "common.h"

extern s32 language_current;
extern u8 language_isEuropean;
extern s32 D_00693A70;
extern s32 D_00693A74;
extern s32 D_00693A78;

/* Gives the text pattern for the file names of the five saves for the region of the game. */
s32 mgsMemoryCheck_getSaveNameFormat(void) {
    if (language_isEuropean != 0) {
        return D_00693A74;
    }
    if (language_current == 2) {
        return D_00693A70;
    }
    return D_00693A78;
}
