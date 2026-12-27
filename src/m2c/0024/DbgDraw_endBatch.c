#include "common.h"
#include "m2c_macros.h"

void RenderContext_endPacket();
extern struct { u8 active, pending; u8 pad[10]; s128 *value; u8 reserved[12]; s32 handle; } D_0073F210;

/* Ends a series of lines drawn at once and closes its drawing packet. */
void DbgDraw_endBatch(void) {
    if (!D_0073F210.pending) RenderContext_endPacket(D_0073F210.handle, D_0073F210.value);
    D_0073F210.active = 0;
    D_0073F210.pending = 0;
}
