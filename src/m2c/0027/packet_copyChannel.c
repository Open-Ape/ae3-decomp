#include "common.h"

extern u64 *dmaPacket_addTag(u64 *, s32, s32, s64, u32, s64);
extern s32 pictureHeight;

u64 *packet_copyChannel(u64 *p, s32 mode, u64 src, u64 dst)
{
    int i;
    u64 offset;
    src <<= 5;
    dst <<= 5;
    if (mode == 1)
        offset = 8;
    else if (mode == 2)
        offset = 16;
    else
        offset = 0;
    for (i = 0; i < pictureHeight / 32; i++) {
        const u64 *source = &src;
        u64 step = i << 8;
        p = dmaPacket_addTag(p, 12, 0x10, 0, 0x13000000, 0x5000000C);
        p[0] = (1ULL << 60) | 0x800b;
        p[1] = 0xe;
        p[2] = ((dst + step) << 32) | (*source + step) | 0x1402000014020000ULL;
        p[3] = 0x50;
        p[4] = offset | (0x3000003ULL << 35);
        p[5] = 0x51;
        p[6] = (1ULL << 42) | 8;
        p[7] = 0x52;
        p[8] = 2;
        p[9] = 0x53;
        p[10] = (offset + 32) | (0x3000007ULL << 35);
        p[11] = 0x51;
        p[12] = 2;
        p[13] = 0x53;
        p[14] = (offset + 64) | (0x300000bULL << 35);
        p[15] = 0x51;
        p[16] = 2;
        p[17] = 0x53;
        p[18] = (offset + 96) | (0x300000fULL << 35);
        p[19] = 0x51;
        p[20] = 2;
        p[21] = 0x53;
        p[22] = 0;
        p[23] = 0x3f;
        p += 24;
    }
    return p;
}
