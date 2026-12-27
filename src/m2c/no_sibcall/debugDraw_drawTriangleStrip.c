#include "common.h"

void *dmaPacket_addColoredTriangleStrip(void *, s32, s32, s32, s32, s32, s32);

/* Adds a strip of triangles with a matrix and a color for each corner to the packet of the graphics chip; most filled
 * debug shapes use it. */
void *debugDraw_drawTriangleStrip(void *self, s32 unused, s32 a, s32 b, s32 c, s32 d, s32 e) {
    return dmaPacket_addColoredTriangleStrip(self, a, b, c, d, e, 0);
}
