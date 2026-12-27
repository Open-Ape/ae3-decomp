#include "common.h"

void *dmaPacket_addTriangleStrip(int, int, int, int, int, int, int, int);

/* Appends a triangle strip with a colour for every point; many effects of the game draw with it. */
void *dmaPacket_addColoredTriangleStrip(int a, int b, int c, int d, int e, int f, int g)
{
    return dmaPacket_addTriangleStrip(a, b, c, d, 0, e, f, g);
}
