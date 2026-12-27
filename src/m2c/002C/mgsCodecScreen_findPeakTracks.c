#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsCodecScreen_initTrack();
extern M2C_UNK D_006FC108;
extern M2C_UNK D_006FC110;
extern M2C_UNK D_006FC118;
extern M2C_UNK D_006FC120;
extern M2C_UNK D_006FC128;
extern M2C_UNK D_006FC130;

/* Finds the six moving parts of the radio's level meter by name when the radio screen is loaded. */
void mgsCodecScreen_findPeakTracks(s32 arg0, s32 arg1) {
    mgsCodecScreen_initTrack(arg1, arg0, &D_006FC108, 0xF);
    mgsCodecScreen_initTrack(arg1 + 0x10, arg0, &D_006FC110, 0xF);
    mgsCodecScreen_initTrack(arg1 + 0x20, arg0, &D_006FC118, 0xF);
    mgsCodecScreen_initTrack(arg1 + 0x30, arg0, &D_006FC120, 0xF);
    mgsCodecScreen_initTrack(arg1 + 0x40, arg0, &D_006FC128, 0xF);
    mgsCodecScreen_initTrack(arg1 + 0x50, arg0, &D_006FC130, 0xF);
}
