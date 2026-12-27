#include "common.h"
#include "m2c_macros.h"

M2C_UNK DrawQueue_endUnalignedPacket(void *, s32);

/* Closes a packet opened with RenderContext_beginUnalignedFirstPacket. No caller in the game. */
void RenderContext_endUnalignedFirstPacket(void *arg0, s32 arg1) {
    DrawQueue_endUnalignedPacket(M2C_FIELD(arg0, s32 *, 0x81C), arg1);
}
