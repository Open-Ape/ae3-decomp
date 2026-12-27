#include "common.h"

extern u64 *dmaPacket_addDirect(u64 *packet, s32 qwc, s32 id, s64 address);

/* A single REGLIST loop with the end-of-packet bit set. */
#define GIF_REGLIST(nreg) (((u64)(nreg) << 60) | ((u64)1 << 58) | 0x8001)

u64 *dmaPacket_addGouraudTriangle(u64 *out, u64 xyz0, u64 xyz1, u64 xyz2, u64 color0, u64 color1, u64 color2)
{
    register u64 *packet __asm__("a0") = out;
    packet[11] = xyz2;
    packet[6] = color0;
    packet[8] = color1;
    packet[2] = GIF_REGLIST(8);
    packet[7] = xyz0;
    packet[10] = color2;
    packet[3] = 0x515151f0;
    packet[9] = xyz1;
    packet[4] = 0x4b;
    return dmaPacket_addDirect(packet, 5, 0x10, 0) + 10;
}

u64 *dmaPacket_addGouraudUvTriangle(u64 *out, u64 xyz0, u64 xyz1, u64 xyz2, u64 uv0, u64 uv1, u64 uv2, u64 color0, u64 color1, u64 color2)
{
    register u64 *packet __asm__("a0") = out;
    packet[13] = xyz2;
    packet[2] = GIF_REGLIST(10);
    packet[5] = uv0;
    packet[3] = 0x5135135130ULL;
    packet[7] = xyz0;
    packet[6] = color0;
    packet[4] = 0x15b;
    packet[8] = uv1;
    packet[9] = color1;
    packet[10] = xyz1;
    packet[11] = uv2;
    packet[12] = color2;
    return dmaPacket_addDirect(packet, 6, 0x10, 0) + 12;
}

u64 *dmaPacket_addGouraudStTriangle(u64 *out, u64 xyz0, u64 xyz1, u64 xyz2, u64 st0, u64 st1, u64 st2, u64 color0, u64 color1, u64 color2)
{
    register u64 *packet __asm__("a0") = out;
    packet[13] = xyz2;
    packet[2] = GIF_REGLIST(10);
    packet[5] = st0;
    packet[3] = 0x5125125120ULL;
    packet[7] = xyz0;
    packet[6] = color0;
    packet[4] = 0x5b;
    packet[8] = st1;
    packet[9] = color1;
    packet[10] = xyz1;
    packet[11] = st2;
    packet[12] = color2;
    return dmaPacket_addDirect(packet, 6, 0x10, 0) + 12;
}
