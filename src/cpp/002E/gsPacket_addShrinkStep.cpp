/* Draws one step of the screen reduction. The steps are packed beside and below each other in a 512 pixel wide page:
 * each one halves the width or the height of the step before it, and the first one reads the screen itself. */
#include "common.h"

extern "C" {
extern s32 pictureHeight; /* screen height */
extern const u64 D_00700FD0; /* vertex color */
s64 screen_getDrawPage(); /* frame page of the screen */
u64 *gsPacket_addDrawSettings(u64 *packet, u64 frame, u64 test, u64 alpha, u64 tex0, u64 rgbaq);
/* Adds a textured rectangle. Positions and sizes are in 1/16 pixel. */
u64 *gsPacket_addSprite(u64 *packet, s32 x, s32 y, s32 width, s32 height, s32 u, s32 v, s32 uSize, s32 vSize, s32 z);
u64 *gsPacket_addShrinkStep(u64 *packet, u64 page, u64 test, s32 step);
}

u64 *gsPacket_addShrinkStep(u64 *packet, u64 page, u64 test, s32 step)
{
    u64 source = screen_getDrawPage(); /* the first step reads the screen */
    s32 screenHeight = pictureHeight;
    s32 width = 512 >> ((step + 1) / 2);
    s32 height = screenHeight >> (step / 2 + 1);
    s32 u0, v0, u1, v1;

    if (step > 0) {
        bool odd = step & 1;
        bool even = (step + 1) & 1;
        source = page;
        u0 = width * (~step & 1) * 16 + (odd ? 16 : 8);
        u1 = width * 32 + (odd ? 16 : 8);
        v0 = height * (step & 1) * 16 + (even ? 16 : 8);
        v1 = height * 32 + (even ? 16 : 8);
    } else {
        u0 = 8;
        v0 = 16;
        u1 = 512 * 16 + 8;
        v1 = screenHeight * 16 + 16;
    }

    packet = gsPacket_addDrawSettings(packet, page | 0x80000, test, ((u64)1 << 39) | 0x2A, (source << 5) | ((u64)0x35401 << 17),
                           D_00700FD0);
    s32 x = width * (step & 1) + 0x700;
    s32 y = height * (~step & 1) - screenHeight / 2 + 0x800;
    return gsPacket_addSprite(packet, x << 4, y << 4, width << 4, height << 4, u0, v0, u1 - u0, v1 - v0, 0);
}
