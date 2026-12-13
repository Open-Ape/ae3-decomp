#include "common.h"

u8 *func_0050CB78(u8 *p, const u8 *q)
{
    int i;
    *(u128 *)p = 0;
    for (i = 0; i < 16; i++) {
        u8 ch = q[i];
        if (!ch)
            break;
        p[i] = ch;
    }
    return p;
}
