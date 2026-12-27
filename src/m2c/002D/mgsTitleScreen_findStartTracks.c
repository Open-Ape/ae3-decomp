#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD380;
extern M2C_UNK D_006FD390;

/* Prepares the animation records of the line that asks to press start. */
void mgsTitleScreen_findStartTracks(s32 arg0, void *arg1) {
    mgsTitleScreen_initTrack(arg1, arg0, &D_006FD380, 0xB5);
    mgsTitleScreen_initTrack(arg1 + 0x10, arg0, &D_006FD390, 0xB5);
}
