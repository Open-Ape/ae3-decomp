#include "common.h"

extern u64 *dmaPacket_addDirect(u64 *packet, s32 qwc, s32 id, s64 address);

/* A single REGLIST loop with the end-of-packet bit set. */
#define GIF_REGLIST(nreg) (((u64)(nreg) << 60) | ((u64)1 << 58) | 0x8001)

u64 *dmaPacket_addGouraudLine(u64 *out, u64 xyz0, u64 xyz1, u64 color0, u64 color1)
{
    register u64 *packet __asm__("a0") = out;
    packet[9] = xyz1;
    packet[8] = color1;
    packet[2] = GIF_REGLIST(6);
    packet[3] = 0x5151f0;
    packet[6] = color0;
    packet[7] = xyz0;
    packet[4] = 0x49;
    return dmaPacket_addDirect(packet, 4, 0x10, 0) + 8;
}

u64 *dmaPacket_addGouraudUvLine(u64 *out, u64 xyz0, u64 xyz1, u64 uv0, u64 uv1, u64 color0, u64 color1)
{
    register u64 *packet __asm__("a0") = out;
    packet[10] = xyz1;
    packet[6] = color0;
    packet[8] = uv1;
    packet[2] = GIF_REGLIST(8);
    packet[7] = xyz0;
    packet[5] = uv0;
    packet[3] = 0xf5135130;
    packet[9] = color1;
    packet[4] = 0x159;
    return dmaPacket_addDirect(packet, 5, 0x10, 0) + 10;
}

u64 *dmaPacket_addGouraudStLine(u64 *out, u64 xyz0, u64 xyz1, u64 st0, u64 st1, u64 color0, u64 color1)
{
    register u64 *packet __asm__("a0") = out;
    packet[10] = xyz1;
    packet[6] = color0;
    packet[8] = st1;
    packet[2] = GIF_REGLIST(8);
    packet[7] = xyz0;
    packet[5] = st0;
    packet[3] = 0xf5125120;
    packet[9] = color1;
    packet[4] = 0x59;
    return dmaPacket_addDirect(packet, 5, 0x10, 0) + 10;
}
