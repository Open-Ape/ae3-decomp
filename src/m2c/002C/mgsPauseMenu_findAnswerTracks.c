#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsPauseMenu_initTrack();
extern M2C_UNK D_006FBB58;
extern M2C_UNK D_006FBB60;
extern M2C_UNK D_006FBB68;
extern M2C_UNK D_006FBB70;
extern M2C_UNK D_006FBB78;
extern M2C_UNK D_006FBB80;

/* Finds the pictures of the yes and no question by name when the menu is loaded. */
void mgsPauseMenu_findAnswerTracks(s32 arg0, s32 arg1) {
    mgsPauseMenu_initTrack(arg1, arg0, &D_006FBB58, 5);
    mgsPauseMenu_initTrack(arg1 + 0x10, arg0, &D_006FBB60, 5);
    mgsPauseMenu_initTrack(arg1 + 0x20, arg0, &D_006FBB68, 5);
    mgsPauseMenu_initTrack(arg1 + 0x30, arg0, &D_006FBB70, 5);
    mgsPauseMenu_initTrack(arg1 + 0x40, arg0, &D_006FBB78, 5);
    mgsPauseMenu_initTrack(arg1 + 0x50, arg0, &D_006FBB80, 5);
}
