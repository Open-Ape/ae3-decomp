#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsHintScreen_initTrack();
extern M2C_UNK D_006F9CD8;
extern M2C_UNK D_006F9CE0;
extern M2C_UNK D_006F9CE8;
extern M2C_UNK D_006F9CF0;
extern M2C_UNK D_006F9CF8;
extern M2C_UNK D_006F9D00;

/* Prepares the animation records of the six cursor pictures, one for each line. */
void mgsHintScreen_findCursorTracks(s32 arg0, s32 arg1) {
    mgsHintScreen_initTrack(arg1, arg0, &D_006F9CD8, 0xF);
    mgsHintScreen_initTrack(arg1 + 0x10, arg0, &D_006F9CE0, 0xF);
    mgsHintScreen_initTrack(arg1 + 0x20, arg0, &D_006F9CE8, 0xF);
    mgsHintScreen_initTrack(arg1 + 0x30, arg0, &D_006F9CF0, 0xF);
    mgsHintScreen_initTrack(arg1 + 0x40, arg0, &D_006F9CF8, 0xF);
    mgsHintScreen_initTrack(arg1 + 0x50, arg0, &D_006F9D00, 0xF);
}
