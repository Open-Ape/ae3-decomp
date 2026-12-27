#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD0B0;
extern M2C_UNK D_006FD0C0;
extern M2C_UNK D_006FD0D0;

/* Prepares the animation records of the bars at the upper and lower edge of the screen. */
void mgsSpecialScreen_findBorderTracks(s32 arg0, void *arg1) {
    mgsSpecialScreen_initTrack(arg1, arg0, &D_006FD0B0, 0x14);
    mgsSpecialScreen_initTrack(arg1 + 0x10, arg0, &D_006FD0C0, 0x14);
    mgsSpecialScreen_initTrack(arg1 + 0x20, arg0, &D_006FD0D0, 0x14);
}
