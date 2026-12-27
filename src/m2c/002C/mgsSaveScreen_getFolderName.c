#include "common.h"

extern s32 language_current;
extern u8 language_isEuropean;
extern s32 D_00693CB0;
extern s32 D_00693CB4;
extern s32 D_00693CB8;

/* Gives the folder on the memory card in which the mini game Mesal Gear Solid keeps its saves, by the edition of the
 * game. */
s32 mgsSaveScreen_getFolderName(void) {
    if (language_isEuropean != 0) {
        return D_00693CB4;
    }
    if (language_current == 2) {
        return D_00693CB0;
    }
    return D_00693CB8;
}
