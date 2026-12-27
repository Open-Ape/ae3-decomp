#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsStatus_initTrack();
extern M2C_UNK D_006F9FC0;
extern M2C_UNK D_006F9FC8;
extern M2C_UNK D_006F9FD0;
extern M2C_UNK D_006F9FD8;
extern M2C_UNK D_006F9FE0;
extern M2C_UNK D_006F9FE8;

/* Looks up the pictures of the health display after its layout is loaded. */
void mgsStatus_findHealthTracks(s32 arg0, void *arg1) {
    mgsStatus_initTrack(arg1, arg0, &D_006F9FC0, 2);
    mgsStatus_initTrack(arg1 + 0x10, arg0, &D_006F9FC8, 2);
    mgsStatus_initTrack(arg1 + 0x20, arg0, &D_006F9FD0, 2);
    mgsStatus_initTrack(arg1 + 0x30, arg0, &D_006F9FD8, 2);
    mgsStatus_initTrack(arg1 + 0x40, arg0, &D_006F9FE0, 2);
    mgsStatus_initTrack(arg1 + 0x50, arg0, &D_006F9FE8, 1);
}
