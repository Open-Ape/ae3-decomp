#include "common.h"

extern u64 *dmaPacket_addDirect(u64 *packet, s32 qwc, s32 id, s64 address);

/* One loop with EOP set, REGLIST format and four GS register selectors. */
#define POINT_GIFTAG (((u64)4 << 60) | ((u64)1 << 58) | 0x8001)

u64 *dmaPacket_addPoint(u64 *out, u64 xyz, u64 color)
{
    register u64 *packet __asm__("a0") = out;
    packet[2] = POINT_GIFTAG;
    packet[6] = xyz;
    packet[3] = 0xf510;
    packet[4] = 0x40;
    packet[5] = color;
    return dmaPacket_addDirect(packet, 3, 0x10, 0) + 6;
}

u64 *dmaPacket_addUvPoint(u64 *out, u64 xyz, u64 uv, u64 color)
{
    register u64 *packet __asm__("a0") = out;
    packet[7] = xyz;
    packet[2] = POINT_GIFTAG;
    packet[3] = 0x5130;
    packet[4] = 0x150;
    packet[5] = uv;
    packet[6] = color;
    return dmaPacket_addDirect(packet, 3, 0x10, 0) + 6;
}

u64 *dmaPacket_addStPoint(u64 *out, u64 xyz, u64 st, u64 color)
{
    register u64 *packet __asm__("a0") = out;
    packet[7] = xyz;
    packet[2] = POINT_GIFTAG;
    packet[3] = 0x5120;
    packet[4] = 0x50;
    packet[5] = st;
    packet[6] = color;
    return dmaPacket_addDirect(packet, 3, 0x10, 0) + 6;
}
