#include "common.h"
/* Appends a DMA tag with its two VIF commands to a packet and returns the new end. */
u64 *dmaPacket_addTag(u64 *p, s32 a, s32 b, s64 c, u32 d, s64 e)
{
    p[0] = (c << 32) | (u32)(b << 24) | (u16)a;
    p[1] = (e << 32) | d;
    return p + 2;
}
