#include "common.h"

/* Appends the target, texture, blending, test and colour for the next sprite and returns the end of the packet. */
u64 *gsPacket_addDrawSettings(u64 *p, u64 frame, u64 test, u64 alpha, u64 tex0, u64 rgbaq)
{
    u32 vif0 = 0x11000000;
    u32 vif1 = 0x50000007;

    p[1] = ((u64)vif1 << 32) | vif0;
    p[0] = 0x10000007;
    p += 2;
    p[0] = ((u64)1 << 60) | 0x8006;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 0x3F;
    p[4] = frame;
    p[5] = 0x4C;
    p[6] = tex0;
    p[7] = 0x6;
    p[8] = alpha;
    p[9] = 0x42;
    p[10] = test;
    p[11] = 0x47;
    p[12] = rgbaq;
    p[13] = 0x1;
    return p + 14;
}
