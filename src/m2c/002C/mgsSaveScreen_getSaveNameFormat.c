#include "common.h"

extern s32 language_current;
extern u8 language_isEuropean;
extern s32 D_00693CC0;
extern s32 D_00693CC4;
extern s32 D_00693CC8;

/* Gives the format string for the names of the five save files of the mini game, by the edition of the game. */
s32 mgsSaveScreen_getSaveNameFormat(void) {
    if (language_isEuropean != 0) {
        return D_00693CC4;
    }
    if (language_current == 2) {
        return D_00693CC0;
    }
    return D_00693CC8;
}
