#include "common.h"

/* std::fill<int *, int>(first, last, value) */
void func_004DD010(s32 *first, s32 *last, const s32 *value)
{
    for (; first != last; ++first)
        *first = *value;
}
