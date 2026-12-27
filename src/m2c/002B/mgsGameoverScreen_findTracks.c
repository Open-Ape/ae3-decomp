#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsGameoverScreen_initTrack();
extern M2C_UNK D_006F9720;
extern M2C_UNK D_006F9730;
extern M2C_UNK D_006F9740;
extern M2C_UNK D_006F9750;

/* Prepares the animation records of the two answers and their effects. */
void mgsGameoverScreen_findTracks(s32 arg0, s32 arg1) {
    mgsGameoverScreen_initTrack(arg1, arg0, &D_006F9720, 1);
    mgsGameoverScreen_initTrack(arg1 + 0x10, arg0, &D_006F9730, 0x3C);
    mgsGameoverScreen_initTrack(arg1 + 0x20, arg0, &D_006F9740, 1);
    mgsGameoverScreen_initTrack(arg1 + 0x30, arg0, &D_006F9750, 0x3C);
}
