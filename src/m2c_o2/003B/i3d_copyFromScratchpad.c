#include "common.h"

/* Starts the copy of a block (size in units of 16 bytes) from the scratchpad to main memory; used for the matrices of
 * the models. */
void i3d_copyFromScratchpad(void *destination, u32 address, u32 count)
{
    /* matching device: keep the shared register base and channel enable in t6 and t7 */
    register volatile u32 *base asm("t6") = (volatile u32 *)0x10010000;
    register u32 start asm("t7") = 0x100;
    /* matching device: wait for the COP0 channel condition */
    __asm__ volatile("nop\n\tnop\n\tnop\n\tbc0f i3d_copyFromScratchpad" : : "r"(base), "r"(start));
    base[-0x1FF0 / 4] = start;
    /* matching device: order the device register writes */
    __asm__ volatile("sync.p\n\tsync" : : : "memory");
    base[-0x2FE0 / 4] = count;
    base[-0x2F80 / 4] = address;
    base[-0x2FF0 / 4] = (u32)destination;
    base[-0x3000 / 4] = start;
}
