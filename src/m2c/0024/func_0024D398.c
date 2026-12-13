#include "common.h"

u8 *func_0024D398(u8 **p, int size)
{
    u8 *addr = p[3];
    p[4] = addr;
    p[3] = addr + ((size + 15) / 16) * 16;
    return addr;
}
