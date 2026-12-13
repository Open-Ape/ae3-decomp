#include "common.h"

u8 *func_00317B9C(u8 **p, u8 flag)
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
