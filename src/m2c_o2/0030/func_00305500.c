#include "common.h"

int func_00305500(u8 *self, float bound)
{
    int i = 0;
loop:
    {
        u8 *p = self + i * 8;
        if (*(float *)(p + 12) < bound)
            return i;
        i++;
    }
    if (i < 5)
        goto loop;
    return -1;
}
