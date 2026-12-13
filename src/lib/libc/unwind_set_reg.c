#include "common.h"

void _Unwind_SetGR(u64 **saved, int reg, u64 value)
{
    *saved[reg] = value;
}
