#include "common.h"



/* Reads an unsigned LEB128 integer from exception data and returns the position immediately after it. */
const u8 *read_uleb128(const u8 *p, u64 *val)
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
