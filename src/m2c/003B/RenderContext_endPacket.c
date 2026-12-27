#include "common.h"
#include "m2c_macros.h"

s32 DrawQueue_endPacket();
extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Closes the packet that was opened last in the selected drawing state; the argument is its end. */
void RenderContext_endPacket(void *arg0, s32 arg1) {
    DrawQueue_endPacket(M2C_FIELD(arg0, void **, 0x818), arg1);
}
