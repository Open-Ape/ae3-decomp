#include "common.h"

void func_00100100(void)
{
    /* matching device: retain the return-address save in the empty frame. */
    __asm__ volatile ("" : : : "$31");
}
