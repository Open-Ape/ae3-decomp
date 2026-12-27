#include "common.h"

extern s32 D_006318A8;

/* Clears the handle of the caption on the screen before the game starts. */
void captionKeeper_initStatics(s32 arg0, s32 arg1) {
    if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0) {
        D_006318A8 = 0;
    }
}
