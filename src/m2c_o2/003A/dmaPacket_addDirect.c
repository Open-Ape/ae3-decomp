#include "common.h"

/* matching device: the last word is declared with 32 bits here; the definition takes 64 and uses the low half. */
u64 *dmaPacket_addTag(u64 *p, s32 a, s32 b, s64 c, u32 d, s32 e);

/* Appends a DMA tag whose data goes straight to the GS, after VU1 has finished; returns the new end. */
u64 *dmaPacket_addDirect(u64 *p, u16 a, u8 b, s64 c) {
    return dmaPacket_addTag(p, a, b, c, 0x11000000, a | 0x50000000);
}
