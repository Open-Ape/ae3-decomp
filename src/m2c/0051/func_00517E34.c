#include "common.h"

/* std::fill<int *, int>(first, last, value) */
void func_00517E34(s32 *first, s32 *last, const s32 *value)
{
    for (; first != last; ++first)
        *first = *value;
}
