#include "common.h"
#include "m2c_macros.h"

u32 DrawQueue_beginPacket(void *arg0, s32 arg1, s32 arg2);

/* Opens a packet that comes after all drawing states of this context, for example for a colour over the picture;
 * returns where to write. */
u32 RenderContext_beginLastPacket(void *arg0) {
    return DrawQueue_beginPacket(M2C_FIELD(arg0, void **, 0x81C), 2, 0);
}
