#include "common.h"

extern u8 D_00715830[];

s32 func_00370A08(u8 *out, u32 x)
{
    u32 saved = x;
    s32 n = 0;
    while (x) {
        x >>= 4;
        n++;
    }
    x = saved;
    if (!n)
        n++;
    if (out) {
        s32 i = n;
        out += n;
        if (i > 0) {
            do {
                *--out = D_00715830[x & 15];
                x >>= 4;
                i--;
            } while (i);
        }
    }
    return n;
}
