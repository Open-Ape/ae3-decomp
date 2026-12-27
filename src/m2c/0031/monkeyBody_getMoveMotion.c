#include "common.h"

u8 *monkeyBody_getMoveMotion(u8 **p, u8 flag)
{
    u8 *q = p[4];
    if (((int *)p)[16] == 1)
        return q + 448;
    if (flag) {
        if (p[13])
            return q + 320;
        return q + 288;
    }
    return q + 544;
}
