#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FC0E8;
extern M2C_UNK D_006FC0F0;

/* Finds the face and its interference in the picture of one speaker; the third argument is the last frame of the face. */
void mgsCodecScreen_findFaceTracks(s32 arg0, void *arg1, s32 arg2) {
    mgsCodecScreen_initTrack(arg1, arg0, &D_006FC0E8, arg2);
    mgsCodecScreen_initTrack(arg1 + 0x10, arg0, &D_006FC0F0, 3);
}
