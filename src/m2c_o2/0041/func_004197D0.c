#include "common.h"

u32 func_004197D0(void *self, void *state, const char *first, const char *last, u32 limit)
{
    u32 count = last - first;
    return *(count < limit ? &count : &limit);
}
