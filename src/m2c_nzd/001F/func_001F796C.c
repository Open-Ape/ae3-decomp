#include "common.h"

int func_001F796C(const s32 *p)
{
    s32 year = *p;
    if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0))
        return 1;
    return 0;
}
