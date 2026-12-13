#include "common.h"

void func_00517E74(u8 *first, u8 *end, const u8 *value)
{
    while (first != end)
        *first++ = *value;
}
