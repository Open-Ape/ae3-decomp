#include "common.h"

extern u64 *func_003AFDD8(u64 *packet, s32 qwc, s32 id, void *address);
extern void func_003B0098(u64 *out, const void *color, const void *scale);
extern void func_003B0048(u64 *out, const void *position);
extern void func_003BDF40(u64 *out, const void *vector);
extern void func_003BDC30(u64 *out, const void *vector);
extern const u8 D_007207C0[], D_007207B0[];

/* GS PRIM register primitive types and drawing attributes. */
enum {
    GS_POINT = 0, GS_LINE = 1, GS_TRIANGLE = 3, GS_SPRITE = 6,
    GS_IIP = 1 << 3, GS_TME = 1 << 4, GS_ABE = 1 << 6, GS_FST = 1 << 8
};

/* One packed GIF loop, EOP set, with the PRIM register supplied by the tag. */
#define PACKED_GIFTAG(nreg, prim) (((u64)(nreg) << 60) | ((u64)(prim) << 47) | ((u64)1 << 46) | 0x8001)

u64 *func_003B00D0(u64 *packet, const void *pos0, const void *pos1, const void *color)
{
    packet[2] = PACKED_GIFTAG(3, GS_SPRITE | GS_ABE);
    packet[3] = 0x551;
    func_003B0098(packet + 4, color, D_007207C0);
    func_003B0048(packet + 6, pos0);
    func_003B0048(packet + 8, pos1);
    return func_003AFDD8(packet, 4, 0x10, NULL) + 8;
}

u64 *func_003B0168(u64 *packet, const void *pos0, const void *pos1, const void *uv0,
                   const void *uv1, const void *color)
{
    packet[2] = PACKED_GIFTAG(5, GS_SPRITE | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x53531;
    func_003B0098(packet + 4, color, D_007207B0);
    func_003BDF40(packet + 6, uv0);
    func_003B0048(packet + 8, pos0);
    func_003BDF40(packet + 10, uv1);
    func_003B0048(packet + 12, pos1);
    return func_003AFDD8(packet, 6, 0x10, NULL) + 12;
}

u64 *func_003B0230(u64 *packet, const void *pos0, const void *pos1, const void *pos2, const void *color)
{
    packet[2] = PACKED_GIFTAG(4, GS_TRIANGLE | GS_ABE);
    packet[3] = 0x5551;
    func_003B0098(packet + 4, color, D_007207C0);
    func_003B0048(packet + 6, pos0);
    func_003B0048(packet + 8, pos1);
    func_003B0048(packet + 10, pos2);
    return func_003AFDD8(packet, 5, 0x10, NULL) + 10;
}

u64 *func_003B02D8(u64 *packet, const void *pos0, const void *pos1, const void *pos2,
                   const void *uv0, const void *uv1, const void *uv2, const void *color)
{
    packet[2] = PACKED_GIFTAG(7, GS_TRIANGLE | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x5353531;
    func_003B0098(packet + 4, color, D_007207B0);
    func_003BDF40(packet + 6, uv0);
    func_003B0048(packet + 8, pos0);
    func_003BDF40(packet + 10, uv1);
    func_003B0048(packet + 12, pos1);
    func_003BDF40(packet + 14, uv2);
    func_003B0048(packet + 16, pos2);
    return func_003AFDD8(packet, 8, 0x10, NULL) + 16;
}

u64 *func_003B03D0(u64 *packet, const void *pos0, const void *pos1, const void *pos2,
                   const void *color0, const void *color1, const void *color2)
{
    packet[2] = PACKED_GIFTAG(6, GS_TRIANGLE | GS_IIP | GS_ABE);
    packet[3] = 0x515151;
    func_003B0098(packet + 4, color0, D_007207C0);
    func_003B0048(packet + 6, pos0);
    func_003B0098(packet + 8, color1, D_007207C0);
    func_003B0048(packet + 10, pos1);
    func_003B0098(packet + 12, color2, D_007207C0);
    func_003B0048(packet + 14, pos2);
    return func_003AFDD8(packet, 7, 0x10, NULL) + 14;
}

u64 *func_003B04C0(u64 *packet, const void *pos0, const void *pos1, const void *pos2,
                   const void *uv0, const void *uv1, const void *uv2, const void *color0,
                   const void *color1, const void *color2)
{
    packet[2] = PACKED_GIFTAG(9, GS_TRIANGLE | GS_IIP | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x513513513ULL;
    func_003BDF40(packet + 4, uv0);
    func_003B0098(packet + 6, color0, D_007207B0);
    func_003B0048(packet + 8, pos0);
    func_003BDF40(packet + 10, uv1);
    func_003B0098(packet + 12, color1, D_007207B0);
    func_003B0048(packet + 14, pos1);
    func_003BDF40(packet + 16, uv2);
    func_003B0098(packet + 18, color2, D_007207B0);
    func_003B0048(packet + 20, pos2);
    return func_003AFDD8(packet, 10, 0x10, NULL) + 20;
}

u64 *func_003B05E8(u64 *packet, const void *pos0, const void *pos1, const void *color)
{
    packet[2] = PACKED_GIFTAG(3, GS_LINE | GS_ABE);
    packet[3] = 0x551;
    func_003B0098(packet + 4, color, D_007207C0);
    func_003B0048(packet + 6, pos0);
    func_003B0048(packet + 8, pos1);
    return func_003AFDD8(packet, 4, 0x10, NULL) + 8;
}

u64 *func_003B0680(u64 *packet, const void *pos0, const void *pos1, const void *uv0,
                   const void *uv1, const void *color)
{
    packet[2] = PACKED_GIFTAG(5, GS_LINE | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x53531;
    func_003B0098(packet + 4, color, D_007207B0);
    func_003BDF40(packet + 6, uv0);
    func_003B0048(packet + 8, pos0);
    func_003BDF40(packet + 10, uv1);
    func_003B0048(packet + 12, pos1);
    return func_003AFDD8(packet, 6, 0x10, NULL) + 12;
}

u64 *func_003B0748(u64 *packet, const void *pos0, const void *pos1, const void *color0,
                   const void *color1)
{
    packet[2] = PACKED_GIFTAG(4, GS_LINE | GS_IIP | GS_ABE);
    packet[3] = 0x5151;
    func_003B0098(packet + 4, color0, D_007207C0);
    func_003B0048(packet + 6, pos0);
    func_003B0098(packet + 8, color1, D_007207C0);
    func_003B0048(packet + 10, pos1);
    return func_003AFDD8(packet, 5, 0x10, NULL) + 10;
}

u64 *func_003B0800(u64 *packet, const void *pos0, const void *pos1, const void *uv0,
                   const void *uv1, const void *color0, const void *color1)
{
    packet[2] = PACKED_GIFTAG(6, GS_LINE | GS_IIP | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x513513;
    func_003BDF40(packet + 4, uv0);
    func_003B0098(packet + 6, color0, D_007207B0);
    func_003B0048(packet + 8, pos0);
    func_003BDF40(packet + 10, uv1);
    func_003B0098(packet + 12, color1, D_007207B0);
    func_003B0048(packet + 14, pos1);
    return func_003AFDD8(packet, 7, 0x10, NULL) + 14;
}

u64 *func_003B08F0(u64 *packet, const void *pos, const void *color)
{
    packet[2] = PACKED_GIFTAG(2, GS_POINT | GS_ABE);
    packet[3] = 0x51;
    func_003B0098(packet + 4, color, D_007207C0);
    func_003B0048(packet + 6, pos);
    return func_003AFDD8(packet, 3, 0x10, NULL) + 6;
}

u64 *func_003B0970(u64 *packet, const void *pos, const void *tex, const void *color)
{
    packet[2] = PACKED_GIFTAG(3, GS_POINT | GS_TME | GS_ABE | GS_FST);
    packet[3] = 0x513;
    func_003BDC30(packet + 4, tex);
    func_003B0098(packet + 6, color, D_007207B0);
    func_003B0048(packet + 8, pos);
    return func_003AFDD8(packet, 4, 0x10, NULL) + 8;
}
