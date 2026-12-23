#include "common.h"



const u8 *read_sleb128_00426ED8(const u8 *p, s64 *val)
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

    if (shift < 64 && (byte & 0x40) != 0)
        result |= -((u64)1 << shift);

    *val = (s64)result;
    return p;
}
