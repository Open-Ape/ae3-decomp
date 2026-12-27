#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD368;
extern M2C_UNK D_006FD370;

/* Prepares the animation records of the logo and of the copyright line. */
void mgsTitleScreen_findLogoTracks(s32 arg0, void *arg1) {
    mgsTitleScreen_initTrack(arg1, arg0, &D_006FD368, 0x10E);
    mgsTitleScreen_initTrack(arg1 + 0x10, arg0, &D_006FD370, 0x10E);
}
