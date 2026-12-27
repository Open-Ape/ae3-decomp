#include "common.h"
#include "m2c_macros.h"

u32 DrawQueue_beginPacket();

/* Opens a packet in the selected drawing state and returns where to write; the number is its sorting key, which counts
 * only if the state sorts its packets. */
u32 RenderContext_beginPacket(void *arg0, f32 fparg0) {
    s32 i = *(s32 *)&fparg0;
    return DrawQueue_beginPacket(M2C_FIELD(arg0, void **, 0x818), i ^ ((i >> 0x1F) | 0x80000000), 0);
}
