#include "common.h"

void FlushCache(s32);
s32 sceSifSetDma(void *p, s32 n);
s32 sceSifDmaStat(s32 id);

s32 func_00360040(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 buf[4];
    s32 id;

    buf[0] = a1;
    buf[1] = a2;
    buf[2] = a3;
    buf[3] = 0;
    FlushCache(0);
    id = sceSifSetDma(buf, 1);
    while (sceSifDmaStat(id) >= 0)
        ;
    FlushCache(0);
    return id < 0 ? -1 : 0;
}
