#include "common.h"
#include "m2c_macros.h"

s32 DrawQueue_endPacket(void *, s32);
extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Closes the packet opened with RenderContext_beginFirstPacket; the argument is its end. */
s32 RenderContext_endFirstPacket(void *arg0, s32 end) {
    return DrawQueue_endPacket(M2C_FIELD(arg0, void **, 0x81C), end);
}
