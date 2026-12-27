#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsStatus_initTrack();
extern M2C_UNK D_006F9E20;
extern M2C_UNK D_006F9E30;
extern M2C_UNK D_006F9E38;
extern M2C_UNK D_006F9E40;
extern M2C_UNK D_006F9E48;
extern M2C_UNK D_006F9E50;
extern M2C_UNK D_006F9E60;
extern M2C_UNK D_006F9E70;
extern M2C_UNK D_006F9E80;

/* Looks up the pictures of the alarm panel after its layout is loaded and marks the panel as faded out. */
void mgsStatus_findAlertTracks(s32 arg0, void *arg1) {
    mgsStatus_initTrack(arg1 + 0x40, arg0, &D_006F9E20, 0x1E);
    mgsStatus_initTrack(arg1, arg0, &D_006F9E30, 0xA);
    mgsStatus_initTrack(arg1 + 0x10, arg0, &D_006F9E38, 0xA);
    mgsStatus_initTrack(arg1 + 0x20, arg0, &D_006F9E40, 0xA);
    mgsStatus_initTrack(arg1 + 0x30, arg0, &D_006F9E48, 0xA);
    mgsStatus_initTrack(arg1 + 0x50, arg0, &D_006F9E50, 0x3C);
    mgsStatus_initTrack(arg1 + 0x60, arg0, &D_006F9E60, 3);
    mgsStatus_initTrack(arg1 + 0x70, arg0, &D_006F9E70, 0xA);
    mgsStatus_initTrack(arg1 + 0x80, arg0, &D_006F9E80, 0xA);
    M2C_FIELD(arg1, s32 *, 0x90) = -1;
}
