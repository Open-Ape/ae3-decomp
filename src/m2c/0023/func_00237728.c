#include "common.h"

extern u8 D_00649910[];
void func_00237728(void)
{
    int i;
    for (i = 0; i < 570; ++i)
        D_00649910[0xCC + i] = 1;
}
