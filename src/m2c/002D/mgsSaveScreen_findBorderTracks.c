#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FCA50;
extern M2C_UNK D_006FCA60;
extern M2C_UNK D_006FCA70;

/* Prepares the animation records of the bars at the upper and lower edge of the screen. */
void mgsSaveScreen_findBorderTracks(s32 arg0, void *arg1) {
    mgsSaveScreen_initTrack(arg1, arg0, &D_006FCA50, 0x14);
    mgsSaveScreen_initTrack(arg1 + 0x10, arg0, &D_006FCA60, 0x14);
    mgsSaveScreen_initTrack(arg1 + 0x20, arg0, &D_006FCA70, 0x14);
}
