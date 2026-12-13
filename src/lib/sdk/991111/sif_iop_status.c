#include "common.h"

u32 func_00435EF0(u32 reg);

int func_0043F198(void)
{
    u32 status = func_00435EF0(4);
    int ready = 0;
    if (status & 0x10000)
        ready = 1;
    return ready;
}
