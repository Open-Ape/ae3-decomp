#include "common.h"
#include "m2c_macros.h"

s32 DrawQueue_beginUnalignedPacket();

/* Opens a packet in the selected drawing state directly behind the last one, without the alignment to 128 bytes. No
 * caller in the game. */
void RenderContext_beginUnalignedPacket(void *arg0, f32 fparg0) {
    s32 i = *(s32 *)&fparg0;
    DrawQueue_beginUnalignedPacket(M2C_FIELD(arg0, void **, 0x818), i ^ ((i >> 0x1F) | 0x80000000), 0);
}
