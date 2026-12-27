#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsTitleMenu_initTrack();
extern M2C_UNK D_006FD748;
extern M2C_UNK D_006FD758;
extern M2C_UNK D_006FD768;
extern M2C_UNK D_006FD778;

/* Finds the pictures of the two difficulties and their light effects by name when the menu is loaded. */
void mgsTitleMenu_findDifficultyTracks(s32 arg0, s32 arg1) {
    mgsTitleMenu_initTrack(arg1, arg0, &D_006FD748, 0x10);
    mgsTitleMenu_initTrack(arg1 + 0x10, arg0, &D_006FD758, 0x10);
    mgsTitleMenu_initTrack(arg1 + 0x20, arg0, &D_006FD768, 0x10);
    mgsTitleMenu_initTrack(arg1 + 0x30, arg0, &D_006FD778, 0x10);
}
