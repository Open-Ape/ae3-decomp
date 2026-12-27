/* Builds a REGLIST GIF packet (tag NLOOP 1, EOP, NREG 8; registers 0x52525210 + 0x53) after a 16-byte header,
 * hands it to dmaPacket_addDirect and returns the position after the 10 doublewords. The packet pointer stays in a0
 * as retail allocates it (same hard-register local as dmaPacket_addStSprite). */
#include "common.h"
u64 *dmaPacket_addDirect(u64 *p, s32 a, s32 b, s64 c);



u64 *dmaPacket_addUvTriangle(u64 *pkt, u64 a1, u64 a2, u64 a3, u64 t0, u64 t1, u64 t2, u64 t3)
{
    register u64 *p asm("a0") = pkt;
    p[11] = a3;
    p[5] = t3;
    p[6] = t0;
    p[2] = 0x8400000000008001ULL;
    p[7] = a1;
    p[8] = t1;
    p[3] = 0x53535310;
    p[9] = a2;
    p[10] = t2;
    p[4] = 0x153;
    return dmaPacket_addDirect(p, 5, 0x10, 0) + 10;
}
