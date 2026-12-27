#include "common.h"

void *dmaPacket_addDirect(s32, u16, u8, s64);

/* Appends a reference to the six quadwords of GS settings of a texture, so that what follows is drawn with it. */
void *dmaPacket_addTextureSettings(s32 arg0, s32 arg1) {
    return dmaPacket_addDirect(arg0, 6, 0x30, arg1);
}
