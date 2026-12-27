#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006F9C18;
extern M2C_UNK D_006F9C28;
extern M2C_UNK D_006F9C38;

/* Prepares the animation records of the bars at the upper and lower edge of the screen. */
void mgsHintScreen_findBorderTracks(s32 arg0, void *arg1) {
    mgsHintScreen_initTrack(arg1, arg0, &D_006F9C18, 0x14);
    mgsHintScreen_initTrack(arg1 + 0x10, arg0, &D_006F9C28, 0x14);
    mgsHintScreen_initTrack(arg1 + 0x20, arg0, &D_006F9C38, 0x14);
}
