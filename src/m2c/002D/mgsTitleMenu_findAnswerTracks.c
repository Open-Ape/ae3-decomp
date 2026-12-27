#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsTitleMenu_initTrack();
extern M2C_UNK D_006FD780;
extern M2C_UNK D_006FD788;
extern M2C_UNK D_006FD790;
extern M2C_UNK D_006FD798;
extern M2C_UNK D_006FD7A0;
extern M2C_UNK D_006FD7A8;

/* Finds the pictures of the yes and no question by name when the menu is loaded. */
void mgsTitleMenu_findAnswerTracks(s32 arg0, s32 arg1) {
    mgsTitleMenu_initTrack(arg1, arg0, &D_006FD780, 5);
    mgsTitleMenu_initTrack(arg1 + 0x10, arg0, &D_006FD788, 5);
    mgsTitleMenu_initTrack(arg1 + 0x20, arg0, &D_006FD790, 5);
    mgsTitleMenu_initTrack(arg1 + 0x30, arg0, &D_006FD798, 5);
    mgsTitleMenu_initTrack(arg1 + 0x40, arg0, &D_006FD7A0, 5);
    mgsTitleMenu_initTrack(arg1 + 0x50, arg0, &D_006FD7A8, 5);
}
