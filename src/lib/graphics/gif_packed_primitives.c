#include "common.h"

extern u64 *dmaPacket_addDirect(u64 *packet, s32 qwc, s32 id, s64 address);
extern void dmaPacket_convertColor(u64 *out, const void *color, const void *scale);
extern void dmaPacket_convertPosition(u64 *out, const void *position);
extern void I3dVector_floatToFixed4(u64 *out, const void *vector);
extern void I3dVector_copy(u64 *out, const void *vector);
extern const u8 D_007207C0[], D_007207B0[];

/* GS PRIM register primitive types and drawing attributes. */
enum {
    GS_POINT = 0, GS_LINE = 1, GS_TRIANGLE = 3, GS_SPRITE = 6,
    GS_IIP = 1 << 3, GS_TME = 1 << 4, GS_ABE = 1 << 6, GS_FST = 1 << 8
};

/* One packed GIF loop, EOP set, with the PRIM register supplied by the tag. */
#define PACKED_GIFTAG(nreg, prim) (((u64)(nreg) << 60) | ((u64)(prim) << 47) | ((u64)1 << 46) | 0x8001)

u64 *dmaPacket_addSpriteFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *color)
{
    packet[2] = PACKED_GIFTAG(3, GS_SPRITE | GS_ABE);
    packet[3] = 0x551;
    dmaPacket_convertColor(packet + 4, color, D_007207C0);
    dmaPacket_convertPosition(packet + 6, pos0);
    dmaPacket_convertPosition(packet + 8, pos1);
    return dmaPacket_addDirect(packet, 4, 0x10, 0) + 8;
}

u64 *dmaPacket_addUvSpriteFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *uv0,
                   const void *uv1, const void *color)
{
    packet[2] = PACKED_GIFTAG(5, GS_SPRITE | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x53531;
    dmaPacket_convertColor(packet + 4, color, D_007207B0);
    I3dVector_floatToFixed4(packet + 6, uv0);
    dmaPacket_convertPosition(packet + 8, pos0);
    I3dVector_floatToFixed4(packet + 10, uv1);
    dmaPacket_convertPosition(packet + 12, pos1);
    return dmaPacket_addDirect(packet, 6, 0x10, 0) + 12;
}

u64 *dmaPacket_addTriangleFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *pos2, const void *color)
{
    packet[2] = PACKED_GIFTAG(4, GS_TRIANGLE | GS_ABE);
    packet[3] = 0x5551;
    dmaPacket_convertColor(packet + 4, color, D_007207C0);
    dmaPacket_convertPosition(packet + 6, pos0);
    dmaPacket_convertPosition(packet + 8, pos1);
    dmaPacket_convertPosition(packet + 10, pos2);
    return dmaPacket_addDirect(packet, 5, 0x10, 0) + 10;
}

u64 *dmaPacket_addUvTriangleFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *pos2,
                   const void *uv0, const void *uv1, const void *uv2, const void *color)
{
    packet[2] = PACKED_GIFTAG(7, GS_TRIANGLE | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x5353531;
    dmaPacket_convertColor(packet + 4, color, D_007207B0);
    I3dVector_floatToFixed4(packet + 6, uv0);
    dmaPacket_convertPosition(packet + 8, pos0);
    I3dVector_floatToFixed4(packet + 10, uv1);
    dmaPacket_convertPosition(packet + 12, pos1);
    I3dVector_floatToFixed4(packet + 14, uv2);
    dmaPacket_convertPosition(packet + 16, pos2);
    return dmaPacket_addDirect(packet, 8, 0x10, 0) + 16;
}

u64 *dmaPacket_addGouraudTriangleFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *pos2,
                   const void *color0, const void *color1, const void *color2)
{
    packet[2] = PACKED_GIFTAG(6, GS_TRIANGLE | GS_IIP | GS_ABE);
    packet[3] = 0x515151;
    dmaPacket_convertColor(packet + 4, color0, D_007207C0);
    dmaPacket_convertPosition(packet + 6, pos0);
    dmaPacket_convertColor(packet + 8, color1, D_007207C0);
    dmaPacket_convertPosition(packet + 10, pos1);
    dmaPacket_convertColor(packet + 12, color2, D_007207C0);
    dmaPacket_convertPosition(packet + 14, pos2);
    return dmaPacket_addDirect(packet, 7, 0x10, 0) + 14;
}

u64 *dmaPacket_addGouraudUvTriangleFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *pos2,
                   const void *uv0, const void *uv1, const void *uv2, const void *color0,
                   const void *color1, const void *color2)
{
    packet[2] = PACKED_GIFTAG(9, GS_TRIANGLE | GS_IIP | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x513513513ULL;
    I3dVector_floatToFixed4(packet + 4, uv0);
    dmaPacket_convertColor(packet + 6, color0, D_007207B0);
    dmaPacket_convertPosition(packet + 8, pos0);
    I3dVector_floatToFixed4(packet + 10, uv1);
    dmaPacket_convertColor(packet + 12, color1, D_007207B0);
    dmaPacket_convertPosition(packet + 14, pos1);
    I3dVector_floatToFixed4(packet + 16, uv2);
    dmaPacket_convertColor(packet + 18, color2, D_007207B0);
    dmaPacket_convertPosition(packet + 20, pos2);
    return dmaPacket_addDirect(packet, 10, 0x10, 0) + 20;
}

u64 *dmaPacket_addLineFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *color)
{
    packet[2] = PACKED_GIFTAG(3, GS_LINE | GS_ABE);
    packet[3] = 0x551;
    dmaPacket_convertColor(packet + 4, color, D_007207C0);
    dmaPacket_convertPosition(packet + 6, pos0);
    dmaPacket_convertPosition(packet + 8, pos1);
    return dmaPacket_addDirect(packet, 4, 0x10, 0) + 8;
}

u64 *dmaPacket_addUvLineFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *uv0,
                   const void *uv1, const void *color)
{
    packet[2] = PACKED_GIFTAG(5, GS_LINE | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x53531;
    dmaPacket_convertColor(packet + 4, color, D_007207B0);
    I3dVector_floatToFixed4(packet + 6, uv0);
    dmaPacket_convertPosition(packet + 8, pos0);
    I3dVector_floatToFixed4(packet + 10, uv1);
    dmaPacket_convertPosition(packet + 12, pos1);
    return dmaPacket_addDirect(packet, 6, 0x10, 0) + 12;
}

u64 *dmaPacket_addGouraudLineFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *color0,
                   const void *color1)
{
    packet[2] = PACKED_GIFTAG(4, GS_LINE | GS_IIP | GS_ABE);
    packet[3] = 0x5151;
    dmaPacket_convertColor(packet + 4, color0, D_007207C0);
    dmaPacket_convertPosition(packet + 6, pos0);
    dmaPacket_convertColor(packet + 8, color1, D_007207C0);
    dmaPacket_convertPosition(packet + 10, pos1);
    return dmaPacket_addDirect(packet, 5, 0x10, 0) + 10;
}

u64 *dmaPacket_addGouraudUvLineFromVectors(u64 *packet, const void *pos0, const void *pos1, const void *uv0,
                   const void *uv1, const void *color0, const void *color1)
{
    packet[2] = PACKED_GIFTAG(6, GS_LINE | GS_IIP | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x513513;
    I3dVector_floatToFixed4(packet + 4, uv0);
    dmaPacket_convertColor(packet + 6, color0, D_007207B0);
    dmaPacket_convertPosition(packet + 8, pos0);
    I3dVector_floatToFixed4(packet + 10, uv1);
    dmaPacket_convertColor(packet + 12, color1, D_007207B0);
    dmaPacket_convertPosition(packet + 14, pos1);
    return dmaPacket_addDirect(packet, 7, 0x10, 0) + 14;
}

u64 *dmaPacket_addPointFromVectors(u64 *packet, const void *pos, const void *color)
{
    packet[2] = PACKED_GIFTAG(2, GS_POINT | GS_ABE);
    packet[3] = 0x51;
    dmaPacket_convertColor(packet + 4, color, D_007207C0);
    dmaPacket_convertPosition(packet + 6, pos);
    return dmaPacket_addDirect(packet, 3, 0x10, 0) + 6;
}

u64 *dmaPacket_addUvPointFromVectors(u64 *packet, const void *pos, const void *tex, const void *color)
{
    packet[2] = PACKED_GIFTAG(3, GS_POINT | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x513;
    I3dVector_copy(packet + 4, tex);
    dmaPacket_convertColor(packet + 6, color, D_007207B0);
    dmaPacket_convertPosition(packet + 8, pos);
    return dmaPacket_addDirect(packet, 4, 0x10, 0) + 8;
}
