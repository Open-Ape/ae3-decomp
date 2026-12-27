/* Draws one step of the screen reduction back over the whole screen. The steps are packed beside and below each other
 * in a 512 pixel wide page (see gsPacket_addShrinkStep); the texture offset of each step comes from two small tables. */
/* matching device: -fno-cprop-registers keeps the widening of the opacity as its own move. */
#include "common.h"

extern "C" {
extern s32 pictureHeight; /* screen height */
s64 screen_getDrawPage(); /* frame page of the screen */
u64 *gsPacket_addDrawSettings(u64 *packet, u64 frame, u64 test, u64 alpha, u64 tex0, u64 rgbaq);
/* Adds a textured rectangle. Positions and sizes are in 1/16 pixel. */
u64 *gsPacket_addSprite(u64 *packet, s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 uSize, s32 vSize, s32 z);
u64 *gsPacket_addEnlargeStep(u64 *packet, u64 page, u64 test, s32 step, s32 opacity, s32 z, u64 alpha);
}

u64 *gsPacket_addEnlargeStep(u64 *packet, u64 page, u64 test, s32 step, s32 opacity, s32 z, u64 alpha)
{
    u64 source = page << 5;
    u64 color = opacity;
    /* matching device: the result of the first call stays in v0 until the frame register value is formed. */
    register u64 screen asm("v0") = screen_getDrawPage();
    s32 width = 512 >> ((step + 1) / 2);
    s32 screenHeight = pictureHeight;
    s32 height = screenHeight >> (step / 2 + 1);
    s32 x = width * (step & 1);
    s32 y = height * (~step & 1);

    color <<= 24;
    u64 *next = gsPacket_addDrawSettings(packet, screen | 0x80000, test, alpha, source | ((u64)0x35401 << 17),
                              color | 0x3F80000000808080ULL); /* gray 0x80 with q = 1.0 */

    s32 uOffset[6] = {8, 4, 4, 2, 2, 1};
    const s32 vOffset[6] = {4, 4, 2, 2, 1, 1};
    s32 u0 = x * 16 + uOffset[step];
    s32 v0 = y * 16 + vOffset[step];
    s32 u1 = (x + width) * 16;
    s32 v1 = (y + height) * 16;
    s32 top = (0x800 - screenHeight / 2) * 16 - 16;
    /* matching device: the packet pointer stays in v0 until both tables are copied. */
    asm("" : "+m"(uOffset[0]) : "r"(next));
    return gsPacket_addSprite(next, 0x700 * 16 - 16, top, 512 * 16 + 32, screenHeight * 16 + 32, u0, v0,
                         u1 - x * 16, v1 - y * 16, z);
}
