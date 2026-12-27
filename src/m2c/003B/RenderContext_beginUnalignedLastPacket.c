#include "common.h"
#include "m2c_macros.h"

s32 DrawQueue_beginUnalignedPacket(void *arg0, s32 arg1, s32 arg2);

/* Opens a packet without alignment that comes after all drawing states of this context. No caller in the game. */
void RenderContext_beginUnalignedLastPacket(void *arg0) {
    DrawQueue_beginUnalignedPacket(M2C_FIELD(arg0, void **, 0x81C), 2, 0);
}
