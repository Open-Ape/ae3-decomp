#include "common.h"



/* Reads an unsigned number of variable length from exception tables and returns the position after it; copy for the
 * search of frame descriptions. */
const u8 *read_uleb128_fde(const u8 *p, u64 *val)
{
    u32 shift = 0;
    u8 byte;
    u64 result;

    result = 0;
    do {
        byte = *p++;
        result |= (byte & 0x7F) << shift;
        shift += 7;
    } while (byte & 0x80);

    *val = result;
    return p;
}
