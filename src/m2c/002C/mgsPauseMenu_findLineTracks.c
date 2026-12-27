#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsPauseMenu_initTrack();
extern M2C_UNK D_006FBAA8;
extern M2C_UNK D_006FBAB8;
extern M2C_UNK D_006FBAC8;
extern M2C_UNK D_006FBAD8;
extern M2C_UNK D_006FBAE0;
extern M2C_UNK D_006FBAF0;
extern M2C_UNK D_006FBAF8;
extern M2C_UNK D_006FBB08;
extern M2C_UNK D_006FBB10;
extern M2C_UNK D_006FBB20;
extern M2C_UNK D_006FBB28;
extern M2C_UNK D_006FBB30;
extern M2C_UNK D_006FBB38;
extern M2C_UNK D_006FBB40;
extern M2C_UNK D_006FBB48;
extern M2C_UNK D_006FBB50;

/* Finds all pictures of the pause menu's main layout by name when the menu is loaded. */
void mgsPauseMenu_findLineTracks(s32 arg0, s32 arg1) {
    mgsPauseMenu_initTrack(arg1, arg0, &D_006FBAA8, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x10, arg0, &D_006FBAB8, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x20, arg0, &D_006FBAC8, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x30, arg0, &D_006FBAD8, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x40, arg0, &D_006FBAE0, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x50, arg0, &D_006FBAF0, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x60, arg0, &D_006FBAF8, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x70, arg0, &D_006FBB08, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x80, arg0, &D_006FBB10, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0x90, arg0, &D_006FBB20, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0xA0, arg0, &D_006FBB28, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0xB0, arg0, &D_006FBB30, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0xC0, arg0, &D_006FBB38, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0xD0, arg0, &D_006FBB40, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0xE0, arg0, &D_006FBB48, 0x17);
    mgsPauseMenu_initTrack(arg1 + 0xF0, arg0, &D_006FBB50, 0x17);
}
