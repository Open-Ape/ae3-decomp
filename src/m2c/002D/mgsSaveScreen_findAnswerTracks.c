#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsSaveScreen_initTrack();
extern M2C_UNK D_006FCC50;
extern M2C_UNK D_006FCC58;
extern M2C_UNK D_006FCC60;
extern M2C_UNK D_006FCC68;
extern M2C_UNK D_006FCC70;
extern M2C_UNK D_006FCC78;

/* Prepares the animation records of the pictures for the answers yes and no. */
void mgsSaveScreen_findAnswerTracks(s32 arg0, s32 arg1) {
    mgsSaveScreen_initTrack(arg1, arg0, &D_006FCC50, 5);
    mgsSaveScreen_initTrack(arg1 + 0x10, arg0, &D_006FCC58, 5);
    mgsSaveScreen_initTrack(arg1 + 0x20, arg0, &D_006FCC60, 5);
    mgsSaveScreen_initTrack(arg1 + 0x30, arg0, &D_006FCC68, 5);
    mgsSaveScreen_initTrack(arg1 + 0x40, arg0, &D_006FCC70, 5);
    mgsSaveScreen_initTrack(arg1 + 0x50, arg0, &D_006FCC78, 5);
}
