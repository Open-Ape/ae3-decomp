#include "common.h"

extern u32 D_0062EC20[];

u32 crc32(u8 *p, s32 len)
{
    u32 crc = -1;

    while (--len >= 0) {
        crc = (crc >> 8) ^ D_0062EC20[(*p++ ^ crc) & 0xFF];
    }
    return crc;
}
