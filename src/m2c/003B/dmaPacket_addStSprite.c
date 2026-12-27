#include "common.h"

/* Builds a REGLIST GIF packet for one textured sprite (PRIM 0x156, RGBAQ, UV/XYZ2 twice) after a 16-byte header,
 * hands it to dmaPacket_addDirect and returns the position after the 8 doublewords.
 * The packet pointer stays in a0 (as retail allocates it: with an ordinary parameter GCC 3.2 takes t6 for it and
 * shifts the two argument copies from t5/t6 to t4/t5); a hard-register local gives that allocation. */
u64 *dmaPacket_addDirect(u64 *p, s32 a, s32 b, s64 c);




/* Appends a textured rectangle from register values, with texture coordinates between 0 and 1 instead of texels. No
 * caller in the game. */
u64 *dmaPacket_addStSprite(u64 *pkt, u64 xyz0, u64 xyz1, u64 uv0, u64 uv1, u64 rgba)
{
    register u64 *p asm("a0") = pkt;
    p[2] = 0x6400000000008001; /* GIF tag: NLOOP 1, EOP, REGLIST, NREG 6 */
    p[9] = xyz1;
    p[3] = 0x525210; /* PRIM, RGBAQ, UV, XYZ2, UV, XYZ2 */
    p[4] = 0x56;
    p[7] = xyz0;
    p[6] = uv0;
    p[5] = rgba;
    p[8] = uv1;
    return dmaPacket_addDirect(p, 4, 0x10, 0) + 8;
}
