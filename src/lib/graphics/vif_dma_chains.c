#include "common.h"

typedef union {
    u64 halves[2];
    u32 words[4];
} DmaTag;

typedef struct {
    u32 address;
} DmaAddress;

extern u8 D_007209B0[];

void i3dStripBatch_addSetup(u64 *packet, u8 alternate)
{
    const u8 *source = alternate ? D_007209B0 + 0x60 : D_007209B0;
    packet[0] = ((u64)(u32)source << 32) | 0x30000006;
    /* VIF STMASK followed by the write mask. */
    packet[1] = 0xffffff3f20000000ULL;
}

/* Emit two DMA CALL tags for each enabled index. */
DmaTag *dmaPacket_addLayerCalls(DmaTag *packet, const s8 *indices, const DmaAddress *first, const DmaAddress *second, u32 count)
{
    u32 i;
    for (i = 0; i < count; i++, first++) {
        s32 index = indices[i];
        if (index != -1) {
            packet->halves[0] = ((u64)first->address << 32) | 0x50000000;
            packet->halves[1] = 0;
            packet++;
            packet->halves[0] = ((u64)second[index].address << 32) | 0x50000000;
            packet->halves[1] = 0;
            packet++;
        }
    }
    return packet;
}
