#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsSaveScreen_initTrack();
extern M2C_UNK D_006FCA88;
extern M2C_UNK D_006FCA98;
extern M2C_UNK D_006FCAA8;
extern M2C_UNK D_006FCAB8;
extern M2C_UNK D_006FCAC8;

/* Prepares the animation records of the five cursor pictures, one for each save file. */
void mgsSaveScreen_findCursorTracks(s32 arg0, s32 arg1) {
    mgsSaveScreen_initTrack(arg1, arg0, &D_006FCA88, 0xF);
    mgsSaveScreen_initTrack(arg1 + 0x10, arg0, &D_006FCA98, 0xF);
    mgsSaveScreen_initTrack(arg1 + 0x20, arg0, &D_006FCAA8, 0xF);
    mgsSaveScreen_initTrack(arg1 + 0x30, arg0, &D_006FCAB8, 0xF);
    mgsSaveScreen_initTrack(arg1 + 0x40, arg0, &D_006FCAC8, 0xF);
}
