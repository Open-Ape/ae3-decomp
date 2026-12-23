#include "common.h"

u32 sceSifGetReg(u32 reg);

int sceSifIsAliveIop(void)
{
    u32 status = sceSifGetReg(4);
    int ready = 0;
    if (status & 0x10000)
        ready = 1;
    return ready;
}
