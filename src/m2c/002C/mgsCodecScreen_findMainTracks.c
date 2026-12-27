#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsCodecScreen_initTrack();
extern M2C_UNK D_006FC138;
extern M2C_UNK D_006FC148;
extern M2C_UNK D_006FC158;
extern M2C_UNK D_006FC168;
extern M2C_UNK D_006FC170;
extern M2C_UNK D_006FC178;
extern M2C_UNK D_006FC180;
extern M2C_UNK D_006FC188;
extern M2C_UNK D_006FC190;
extern M2C_UNK D_006FC198;
extern M2C_UNK D_006FC1A8;
extern M2C_UNK D_006FC1B8;
extern M2C_UNK D_006FC1C8;
extern M2C_UNK D_006FC1D8;
extern M2C_UNK D_006FC1E8;

/* Finds the 15 pictures of the radio's main layout by name when the radio screen is loaded. */
void mgsCodecScreen_findMainTracks(s32 arg0, s32 arg1) {
    mgsCodecScreen_initTrack(arg1, arg0, &D_006FC138, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x10, arg0, &D_006FC148, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x20, arg0, &D_006FC158, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x30, arg0, &D_006FC168, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x40, arg0, &D_006FC170, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x50, arg0, &D_006FC178, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x60, arg0, &D_006FC180, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x70, arg0, &D_006FC188, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x80, arg0, &D_006FC190, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x90, arg0, &D_006FC198, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0xA0, arg0, &D_006FC1A8, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0xB0, arg0, &D_006FC1B8, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0xC0, arg0, &D_006FC1C8, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0xD0, arg0, &D_006FC1D8, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0xE0, arg0, &D_006FC1E8, 0x10);
}
