#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006F9D08;
extern M2C_UNK D_006F9D10;
extern M2C_UNK D_006F9D18;

/* Prepares the animation records of the page that explains the controls. */
void mgsHintScreen_findControlsTracks(s32 arg0, void *arg1) {
    mgsHintScreen_initTrack(arg1, arg0, &D_006F9D08, 0xF);
    mgsHintScreen_initTrack(arg1 + 0x10, arg0, &D_006F9D10, 0xF);
    mgsHintScreen_initTrack(arg1 + 0x20, arg0, &D_006F9D18, 0xF);
}
