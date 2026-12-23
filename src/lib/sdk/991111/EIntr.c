#include "common.h"

/* Turns interrupts on and returns 1 if they were already on (COP0 Status.EIE). */
s32 EIntr(void)
{
    u32 status;

    __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    status &= 0x10000;
    __asm__ volatile("ei");
    return status != 0;
}
