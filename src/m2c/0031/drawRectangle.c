#include "common.h"

extern void **renderContexts;
u32 RenderContext_beginPacket(void *, f32);
u64 *dmaPacket_addGsRegister(u64 *, u64, u64);
u64 gs_packXyz(s32, s32, s32);
u64 *dmaPacket_addSprite(u64 *, u64, u64, u64);
void RenderContext_endPacket(void *, u64 *);

/* Draws a rectangle in one colour, which may be transparent; place and size are in 1/16 pixels. */
void drawRectangle(s32 x, s32 y, s32 w, s32 h, u32 color, s32 z, s32 index)
{
    void *ctx = renderContexts[index];
    /* matching device: keep the packet pointer in s8 across both vertex conversions. */
    register u64 *packet asm("$30");
    u64 first, second;
    u64 rgba = color;

    packet = dmaPacket_addGsRegister((u64 *)RenderContext_beginPacket(ctx, 0.0f), 0x42, 0x8000000044ULL);
    first = gs_packXyz(x, y, z);
    second = gs_packXyz(x + w, y + h, z);
    RenderContext_endPacket(ctx, dmaPacket_addSprite(packet, first, second, rgba));
}
