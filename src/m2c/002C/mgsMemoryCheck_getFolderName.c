#include "common.h"

extern s32 language_current;
extern u8 language_isEuropean;
extern s32 D_00693A60;
extern s32 D_00693A64;
extern s32 D_00693A68;

/* Gives the name of the memory card folder with the Mesal Gear Solid saves for the region of the game. */
s32 mgsMemoryCheck_getFolderName(void) {
    if (language_isEuropean != 0) {
        return D_00693A64;
    }
    if (language_current == 2) {
        return D_00693A60;
    }
    return D_00693A68;
}
