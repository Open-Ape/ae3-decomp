/*
 * The checksum of the saved games.
 *
 * The function has the same name as that of zlib, but other parameters: zlib calls crc32(crc, data, size). Both are linked
 * together, and zlib gets this one. It does no harm as long as zlib reads no data in the format of gzip.
 */
#include "game/system/game_crc32.h"

extern "C" {

extern const u32 crc32_table[256]; /* polynomial 0x04C11DB7, lowest bit first */

u32 crc32(const u8 *data, s32 size)
{
    u32 crc = 0xFFFFFFFF;

    while (--size >= 0)
        crc = (crc >> 8) ^ crc32_table[(*data++ ^ crc) & 0xFF];
    return crc;
}

}
