#include "common.h"
#include "m2c_macros.h"

M2C_UNK dmaPacket_addVramCopy(s32, s32, s32, s32);

/* Appends the commands that move a texture or palette inside video memory after its place has changed; returns the new
 * end of the packet. */
void * gsImage_addMove(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return dmaPacket_addVramCopy(arg1, arg2, arg3, M2C_FIELD(arg0, s32 *, 8));
}
