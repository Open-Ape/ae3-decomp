#include "common.h"

/* Index of the first empty slot in a table of 0x80 names of 0x20 bytes, or -1. */
s32 func_0038AC18(u8 *names)
{
    s32 i;

    for (i = 0; i < 0x80; i++, names += 0x20) {
        if (*names == 0)
            return i;
    }
    return -1;
}
