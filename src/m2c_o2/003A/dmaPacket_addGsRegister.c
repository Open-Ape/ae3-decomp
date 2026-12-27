#include "common.h"

u64 *dmaPacket_addDirect(u64 *p, u16 a, u8 b, s64 c);

/* Appends a small DMA block that writes one 64-bit value into one register of the graphics chip; returns the new end
 * of the packet. */
u64 *dmaPacket_addGsRegister(u64 *p, u64 a, u64 b) {
    p[2] = 0x1000000000008001ULL;
    p[3] = 0xE;
    p[4] = b;
    p[5] = a;
    p = dmaPacket_addDirect(p, 2, 0x10, 0);
    return p + 4;
}
