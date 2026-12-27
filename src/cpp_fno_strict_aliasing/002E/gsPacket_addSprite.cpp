/* matching device: -fno-strict-aliasing keeps the vertex stores in retail order. */
#include "common.h"

/* Two corners of a textured sprite: UV, then XYZ. */
struct SpriteVertex {
    s16 u, v;
    s32 pad;
    s16 x, y;
    u32 z;
};

/* matching device: a 32-bit argument passed as bytes stays in its stack slot until it is read. */
struct DepthArg {
    u8 bytes[4];
};

/* Appends a GIF packet with one textured sprite and returns the end of the packet. */
extern "C" u64 *gsPacket_addSprite(u64 *p, s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 uSize, s32 vSize,
                              DepthArg z)
{
    s32 x1 = x + width, y1 = y + height, u1 = u + uSize;
    u32 vif0 = 0x11000000;
    u32 vif1 = 0x50000003;

    p[1] = ((u64)vif1 << 32) | vif0;
    p[0] = 0x10000003;
    p += 2;
    p[0] = ((u64)0x11 << 58) | 0x8001;
    p[1] = 0x53D3;
    /* matching device: finish the header and the three sums before the stack arguments are read. */
    asm("" : "+r"(p), "+r"(x1), "+r"(y1), "+r"(u1) : "m"(p[1]));

    SpriteVertex *s = (SpriteVertex *)(p + 2);
    u32 depth = *(const u32 *)&z;
    s32 v1 = v + vSize;
    /* matching device: the v sum comes before the first vertex store. */
    asm("" : "+r"(x) : "r"(v1));
    s[0].x = x;
    /* matching device: the return pointer is formed after the first vertex store. */
    asm("" : "+r"(p) : "m"(s[0].x), "m"(s[1].v));
    s[1].v = v1;
    s[0].y = y;
    *(s16 *)(p + 2) = u; /* s[0].u */
    s[1].x = x1;
    s[0].z = depth;
    s[1].y = y1;
    s[1].z = depth;
    s[1].u = u1;
    s[0].v = v;
    return p + 6;
}
