#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD348;
extern M2C_UNK D_006FD358;

/* Prepares the animation records of the bars at the upper and lower edge of the title. */
void mgsTitleScreen_findCropTracks(s32 arg0, void *arg1) {
    mgsTitleScreen_initTrack(arg1, arg0, &D_006FD348, 1);
    mgsTitleScreen_initTrack(arg1 + 0x10, arg0, &D_006FD358, 1);
}
