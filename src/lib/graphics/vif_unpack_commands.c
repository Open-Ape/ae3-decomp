#include "common.h"

typedef union {
    u64 dw[2];
    u128 quad;
    u32 w[4];
} Qword;

/* DMA CALL with STCYCL(1, 1) and FLUSHE. */
u64 *dmaPacket_addFlushedCall(u64 *packet, u32 address)
{
    packet[0] = ((u64)address << 32) | 0x50000000;
    u64 cycle = 0x01000101;
    u64 flush = 0x10000000;
    flush <<= 32;
    packet[1] = flush | cycle;
    return packet + 2;
}

/* Upload two V4-32 vectors followed by S-32 data and MSCAL(8). */
Qword *dmaPacket_addBillboard(Qword *packet, const u128 *second, const u128 *first)
{
    packet->dw[0] = 0x10000003;
    u32 cycle = 0x01000101;
    u32 unpack = 0x6c028001;
    u64 vif = unpack;
    vif <<= 32;
    vif |= cycle;
    packet->dw[1] = vif;
    packet++;
    packet[0].quad = *first;
    packet[1].quad = *second;
    packet[2].w[0] = 0x60018000;
    packet[2].w[1] = 0x712;
    packet[2].w[2] = 0x14000008;
    packet[2].w[3] = 0;
    return packet + 3;
}
