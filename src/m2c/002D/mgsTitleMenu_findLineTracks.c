#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsTitleMenu_initTrack();
extern M2C_UNK D_006FD6A0;
extern M2C_UNK D_006FD6B0;
extern M2C_UNK D_006FD6B8;
extern M2C_UNK D_006FD6C8;
extern M2C_UNK D_006FD6D8;
extern M2C_UNK D_006FD6E8;
extern M2C_UNK D_006FD6F8;

/* Finds the title, the border and the five lines of the menu by name when the menu is loaded. */
void mgsTitleMenu_findLineTracks(s32 arg0, s32 arg1) {
    mgsTitleMenu_initTrack(arg1, arg0, &D_006FD6A0, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x10, arg0, &D_006FD6B0, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x20, arg0, &D_006FD6B8, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x30, arg0, &D_006FD6C8, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x40, arg0, &D_006FD6D8, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x50, arg0, &D_006FD6E8, 0x1E);
    mgsTitleMenu_initTrack(arg1 + 0x60, arg0, &D_006FD6F8, 0x1E);
}
