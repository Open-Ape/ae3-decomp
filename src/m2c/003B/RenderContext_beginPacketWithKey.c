#include "common.h"
#include "m2c_macros.h"

void DrawQueue_beginPacket();

/* Opens a packet in the selected drawing state with a ready sorting key; the place to write is probably left as
 * result. No caller in the game. */
void RenderContext_beginPacketWithKey(void *arg0, s32 arg1) {
    DrawQueue_beginPacket(M2C_FIELD(arg0, void **, 0x818), arg1, 0);
    return;
}
