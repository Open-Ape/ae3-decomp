#include "common.h"

extern u64 *func_003AFE58(u64 *packet, u64 reg, u64 value);
extern u64 *func_003AFDD8(u64 *packet, u16 qwc, u8 id, s64 address);

/* Draw a two-corner sprite between writes to GS TEST_1. */
u64 *func_003AFFD0(u64 *packet)
{
    packet = func_003AFE58(packet, 0x47, 0x32001);
    packet = func_003AFDD8(packet, 3, 0x10, 0);
    packet[0] = 0x4400000000008001ULL;
    packet[1] = 0xf550;
    packet[2] = 6;
    packet[3] = 0;
    packet[4] = 0xffffffffU;
    return func_003AFE58(packet + 6, 0x47, 0x50000);
}
