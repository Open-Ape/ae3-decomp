#include "common.h"
#include "m2c_macros.h"

u32 DrawQueue_beginPacket(void *arg0, s32 arg1, s32 arg2);

/* Opens a packet that comes before everything else in this context, for example to prepare the screen; returns where
 * to write. */
u32 RenderContext_beginFirstPacket(void *arg0) {
    return DrawQueue_beginPacket(M2C_FIELD(arg0, void **, 0x81C), 0, 0);
}
