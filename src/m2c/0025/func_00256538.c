#include "common.h"

s32 func_00256538(s32 ***p, int i)
{
    s32 *q = (*p)[1];
    q += i;
    return *q + 80;
}
