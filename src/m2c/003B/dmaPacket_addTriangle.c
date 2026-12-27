/* Builds a REGLIST GIF packet (tag NLOOP 1, EOP, NREG 6; registers PRIM, RGBAQ, XYZ2, XYZ2, NOP, PRIM 0x43 line)
 * after a 16-byte header, hands it to dmaPacket_addDirect and returns the position after the 8 doublewords.
 * The packet pointer stays in a0 as retail allocates it (same hard-register local as dmaPacket_addStSprite). */
#include "common.h"
u64 *dmaPacket_addDirect(u64 *p, s32 a, s32 b, s64 c);

u64 *dmaPacket_addTriangle(u64 *pkt, u64 a1, u64 a2, u64 a3, u64 t0)
{
    register u64 *p asm("a0") = pkt;
    p[8] = a3;
    p[5] = t0;
    p[2] = 0x6400000000008001ULL;
    p[6] = a1;
    p[7] = a2;
    p[3] = 0xF55510;
    p[4] = 0x43;
    return dmaPacket_addDirect(p, 4, 0x10, 0) + 8;
}
