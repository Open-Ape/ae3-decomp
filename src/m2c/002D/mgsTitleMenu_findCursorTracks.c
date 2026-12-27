#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsTitleMenu_initTrack();
extern M2C_UNK D_006FD708;
extern M2C_UNK D_006FD710;
extern M2C_UNK D_006FD720;
extern M2C_UNK D_006FD728;
extern M2C_UNK D_006FD738;

/* Finds the light effects of the five menu lines by name when the menu is loaded. */
void mgsTitleMenu_findCursorTracks(s32 arg0, s32 arg1) {
    mgsTitleMenu_initTrack(arg1, arg0, &D_006FD708, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x10, arg0, &D_006FD710, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x20, arg0, &D_006FD720, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x30, arg0, &D_006FD728, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x40, arg0, &D_006FD738, 0x1E);
}
