#include "common.h"

extern u32 D_0062EC20[256];

/* CRC-32 without the final inversion.
   matching device: zlib's callers declare crc32 with three arguments (crc, data, size); this function takes only the
   data and the size. */
u32 crc32(const u8 *data, s32 size)
{
    u32 crc = 0xFFFFFFFF;

    while (--size >= 0)
        crc = (crc >> 8) ^ D_0062EC20[(*data++ ^ crc) & 0xFF];
    return crc;
}
