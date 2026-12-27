#include "common.h"
#include "m2c_macros.h"

s32 DrawQueue_beginUnalignedPacket();

/* Opens a packet without alignment in the selected drawing state with a ready sorting key. No caller in the game. */
void RenderContext_beginUnalignedPacketWithKey(void *arg0, s32 arg1) {
    DrawQueue_beginUnalignedPacket(M2C_FIELD(arg0, void **, 0x818), arg1, 0);
    return;
}
