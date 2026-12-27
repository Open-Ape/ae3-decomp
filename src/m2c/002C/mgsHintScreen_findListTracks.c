#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsHintScreen_initTrack();
extern M2C_UNK D_006F9C50;
extern M2C_UNK D_006F9C60;
extern M2C_UNK D_006F9C68;
extern M2C_UNK D_006F9C78;
extern M2C_UNK D_006F9C88;
extern M2C_UNK D_006F9C98;
extern M2C_UNK D_006F9CA8;
extern M2C_UNK D_006F9CB8;
extern M2C_UNK D_006F9CC8;
extern M2C_UNK D_006F9CD0;

/* Prepares the animation records of the list: frame, title, six lines and the two arrows. */
void mgsHintScreen_findListTracks(s32 arg0, s32 arg1) {
    mgsHintScreen_initTrack(arg1, arg0, &D_006F9C50, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x10, arg0, &D_006F9C60, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x20, arg0, &D_006F9C68, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x30, arg0, &D_006F9C78, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x40, arg0, &D_006F9C88, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x50, arg0, &D_006F9C98, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x60, arg0, &D_006F9CA8, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x70, arg0, &D_006F9CB8, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x80, arg0, &D_006F9CC8, 0x1E);
    mgsHintScreen_initTrack(arg1 + 0x90, arg0, &D_006F9CD0, 0x1E);
}
