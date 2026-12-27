#include "common.h"

extern s32 RenderContext_getFog(const void *source);
extern u64 *dmaPacket_addCameraCall(u64 *packet, const void *source);
extern u64 *dmaPacket_addFogCall(u64 *packet, const void *source);
extern u64 *dmaPacket_addTag(u64 *packet, u16 qwc, u8 id, s64 address, u32 vif0, s64 vif1);
extern const u128 D_007207B0, D_007207C0;

u64 *dmaPacket_beginBillboards(u64 *packet, const void *source, u8 texture)
{
    s32 fog = RenderContext_getFog(source) != 0;
    packet = dmaPacket_addCameraCall(packet, source);
    if (fog)
        packet = dmaPacket_addFogCall(packet, source);
    packet = dmaPacket_addTag(packet, 2, 0x10, 0, 0x01000101, 0x6c0203f4);
    /* Supply GS PRIM, then the FOG, ST, RGBAQ and XYZ2 register list. */
    packet[0] = (((u64)texture << 4 | (u64)fog << 5 | 0x4d) << 47) | 0x4000400000008000ULL;
    packet[1] = 0x512a;
    *(u128 *)(packet + 2) = *(texture ? &D_007207B0 : &D_007207C0);
    return packet + 4;
}
