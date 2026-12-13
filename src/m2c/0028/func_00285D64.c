#include "common.h"

s32 func_00285D64(s32 ***p, int i)
{
    s32 *q = (*p)[0];
    q += i;
    return *q + 16;
}
