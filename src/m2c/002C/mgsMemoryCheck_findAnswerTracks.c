#include "common.h"
#include "m2c_macros.h"

M2C_UNK mgsMemoryCheck_initTrack();
extern M2C_UNK D_006FAB50;
extern M2C_UNK D_006FAB58;
extern M2C_UNK D_006FAB60;
extern M2C_UNK D_006FAB68;
extern M2C_UNK D_006FAB70;
extern M2C_UNK D_006FAB78;

/* Looks up the pictures of the answers yes and no after the layout is loaded. */
void mgsMemoryCheck_findAnswerTracks(void *arg0, void *arg1) {
    mgsMemoryCheck_initTrack(arg1, arg0, &D_006FAB50, 5);
    mgsMemoryCheck_initTrack(arg1 + 0x10, arg0, &D_006FAB58, 5);
    mgsMemoryCheck_initTrack(arg1 + 0x20, arg0, &D_006FAB60, 5);
    mgsMemoryCheck_initTrack(arg1 + 0x30, arg0, &D_006FAB68, 5);
    mgsMemoryCheck_initTrack(arg1 + 0x40, arg0, &D_006FAB70, 5);
    mgsMemoryCheck_initTrack(arg1 + 0x50, arg0, &D_006FAB78, 5);
}
