#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsSpecialScreen_initTrack();
extern M2C_UNK D_006FD0E8;
extern M2C_UNK D_006FD0F0;
extern M2C_UNK D_006FD0F8;
extern M2C_UNK D_006FD100;
extern M2C_UNK D_006FD108;
extern M2C_UNK D_006FD110;
extern M2C_UNK D_006FD118;
extern M2C_UNK D_006FD128;

/* Prepares the animation records of the three names, their lines, the vertical border and the title. */
void mgsSpecialScreen_findListTracks(s32 arg0, s32 arg1) {
    mgsSpecialScreen_initTrack(arg1, arg0, &D_006FD0E8, 0x1E);
    mgsSpecialScreen_initTrack(arg1 + 0x10, arg0, &D_006FD0F0, 0x1E);
    mgsSpecialScreen_initTrack(arg1 + 0x20, arg0, &D_006FD0F8, 0x1E);
    mgsSpecialScreen_initTrack(arg1 + 0x30, arg0, &D_006FD100, 0x1E);
    mgsSpecialScreen_initTrack(arg1 + 0x40, arg0, &D_006FD108, 0x1E);
    mgsSpecialScreen_initTrack(arg1 + 0x50, arg0, &D_006FD110, 0x1E);
    mgsSpecialScreen_initTrack(arg1 + 0x60, arg0, &D_006FD118, 0x1E);
    mgsSpecialScreen_initTrack(arg1 + 0x70, arg0, &D_006FD128, 0x1E);
}
