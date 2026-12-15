#include "common.h"

int func_003709D4(u8 *out, const u8 *src)
{
    int count = 0;
    u8 c = *src;
    while (c) {
        ++src;
        if (out)
            *out++ = c;
        count++;
        /* matching device: order the next byte load */
        asm volatile("" ::: "memory");
        c = *src;
    }
    return count;
}
