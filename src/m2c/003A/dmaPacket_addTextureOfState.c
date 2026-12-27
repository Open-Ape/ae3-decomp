#include "common.h"

void *dmaPacket_addTextureSettings(s32, s32);

/* Selects a texture of a drawing state for what follows in the packet and counts its use. No caller in the game. */
void dmaPacket_addTextureOfState(s32 arg0, void *arg1, s32 arg2) {
    dmaPacket_addTextureSettings(arg0, GsStateEntry_useTexture(arg1, arg2));
}
