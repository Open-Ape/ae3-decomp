#include "common.h"

/* Number of monkeys of the wanted kinds; flags: 1 normal, 2 secret, 4 bosses, 8 the last Specter. */
s32 MonkeyCounts_getTotal(s32 *p, s32 f)
{
    s32 r = 0;
    u8 b = f & 1;

    if (b) {
        r = p[0];
    }
    if (f & 2) {
        r += p[2];
    }
    if (f & 4) {
        r += p[4];
    }
    if (f & 8) {
        r++;
    }
    return r;
}
