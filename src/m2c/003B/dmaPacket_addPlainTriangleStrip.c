#include "common.h"

void *dmaPacket_addTriangleStrip(int, int, int, int, int, int, int, int);

/* Appends a triangle strip in one colour; used for the shadows. */
void *dmaPacket_addPlainTriangleStrip(int a, int b, int c, int d, int e, int f, int g)
{
    return dmaPacket_addTriangleStrip(a, b, c, d, e, 0, f, g);
}
