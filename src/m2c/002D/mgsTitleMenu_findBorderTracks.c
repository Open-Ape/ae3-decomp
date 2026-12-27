#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FD668;
extern M2C_UNK D_006FD678;
extern M2C_UNK D_006FD688;

/* Finds the bars at the upper and lower edge and the horizontal border by name when the menu is loaded. */
void mgsTitleMenu_findBorderTracks(s32 arg0, void *arg1) {
    mgsTitleMenu_initTrack(arg1, arg0, &D_006FD668, 0x14);
    mgsTitleMenu_initTrack(arg1 + 0x10, arg0, &D_006FD678, 0x14);
    mgsTitleMenu_initTrack(arg1 + 0x20, arg0, &D_006FD688, 0x14);
}
