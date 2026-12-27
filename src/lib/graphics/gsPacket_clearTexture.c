#include "common.h"

void gsPacket_clearTexture(u64 *p) {
    p[0] = 0x1000000000008005ULL;
    p[1] = 0xE;
    p[2] = 0;
    p[3] = 6;
    p[4] = 0;
    p[5] = 0x14;
    p[6] = 0;
    p[7] = 0x16;
    p[8] = 0;
    p[9] = 0x34;
    p[10] = 0;
    p[11] = 0x36;
}
