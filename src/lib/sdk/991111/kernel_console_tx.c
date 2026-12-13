#include "common.h"

int func_00437540(int byte)
{
    u8 *output;
    u32 busy;

    do {
        busy = *(volatile u32 *)0x1000f130 & 0x8000;
        __asm__ volatile(".set noreorder\n\tnop\n\t.set reorder" : "+r"(busy));
    } while (busy);
    output = (u8 *)0x1000f180;
    __asm__("" : "+r"(output));
    *output = byte;
    return byte;
}
